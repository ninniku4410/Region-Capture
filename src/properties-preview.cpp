// Region Capture - OBS Studio plugin
// Copyright (C) 2026 ninniku4410
// SPDX-License-Identifier: GPL-2.0-or-later
#include "properties-preview.h"

#include <graphics/graphics.h>
#include <windows.h>
#include <QAbstractButton>
#include <QBoxLayout>
#include <QDialogButtonBox>
#include <QFrame>
#include <QLabel>
#include <QMetaObject>
#include <QPaintEvent>
#include <QPushButton>
#include <QResizeEvent>
#include <QScreen>
#include <QShowEvent>
#include <QHideEvent>
#include <QTimer>
#include <QWindow>
#include <algorithm>

namespace {

constexpr uint32_t preview_background = 0xFF202020;

class CandidateDisplay final : public QWidget {
public:
    CandidateDisplay(QWidget *parent, obs_source_t *source)
        : QWidget(parent), source_(obs_source_get_ref(source)) {
        setAttribute(Qt::WA_PaintOnScreen);
        setAttribute(Qt::WA_OpaquePaintEvent);
        setAttribute(Qt::WA_NoSystemBackground);
        setAttribute(Qt::WA_DontCreateNativeAncestors);
        setAttribute(Qt::WA_NativeWindow);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        setMinimumSize(20, 100);
        setFocusPolicy(Qt::NoFocus);
    }

    ~CandidateDisplay() override {
        // Remove the callback before releasing its data/source, and tear down
        // the swap chain before QWidget destroys its native child window.
        if (display_) {
            obs_display_remove_draw_callback(display_, draw_preview, this);
            obs_display_destroy(display_);
        }
        if (showing_) obs_source_dec_showing(source_);
        obs_source_release(source_);
    }

    bool initialize() {
        if (!source_) return false;
        gs_init_data info{};
        info.window.hwnd = reinterpret_cast<HWND>(winId());
        if (!info.window.hwnd) return false;
        RECT r{};
        GetClientRect(reinterpret_cast<HWND>(info.window.hwnd), &r);
        info.cx = static_cast<uint32_t>(std::max<LONG>(1, r.right - r.left));
        info.cy = static_cast<uint32_t>(std::max<LONG>(1, r.bottom - r.top));
        info.format = GS_BGRA;
        info.zsformat = GS_ZS_NONE;
        display_ = obs_display_create(&info, preview_background);
        if (!display_) return false;
        obs_display_set_enabled(display_, false);
        obs_source_inc_showing(source_);
        showing_ = true;
        obs_display_add_draw_callback(display_, draw_preview, this);
        if (auto *window = windowHandle()) {
            connect(window, &QWindow::screenChanged, this, [this] {
                resize_display();
                if (display_) obs_display_update_color_space(display_);
            });
        }
        return true;
    }

    obs_source_t *source() const { return source_; }
    void sync_display() {
        if (!display_) return;
        resize_display();
        obs_display_set_enabled(display_, isVisible() && !window()->isMinimized());
    }

protected:
    QPaintEngine *paintEngine() const override { return nullptr; }
    void paintEvent(QPaintEvent *) override {}
    void resizeEvent(QResizeEvent *e) override {
        QWidget::resizeEvent(e);
        resize_display();
    }
    void showEvent(QShowEvent *e) override {
        QWidget::showEvent(e);
        sync_display();
    }
    void hideEvent(QHideEvent *e) override {
        if (display_) obs_display_set_enabled(display_, false);
        QWidget::hideEvent(e);
    }

private:
    obs_source_t *source_ = nullptr;
    obs_display_t *display_ = nullptr;
    bool showing_ = false;
    uint32_t width_ = 0, height_ = 0;

    void resize_display() {
        if (!display_) return;
        RECT r{};
        if (!GetClientRect(reinterpret_cast<HWND>(winId()), &r)) return;
        const auto w = static_cast<uint32_t>(std::max<LONG>(1, r.right - r.left));
        const auto h = static_cast<uint32_t>(std::max<LONG>(1, r.bottom - r.top));
        if (width_ == w && height_ == h) return;
        width_ = w;
        height_ = h;
        obs_display_resize(display_, w, h);
    }

    static void draw_preview(void *data, uint32_t cx, uint32_t cy) {
        auto *self = static_cast<CandidateDisplay *>(data);
        auto *source = self->source_;
        if (!source || obs_source_removed(source) || !cx || !cy) return;
        const auto w = obs_source_get_width(source), h = obs_source_get_height(source);
        if (!w || !h) return;
        const double scale = std::min(static_cast<double>(cx) / w, static_cast<double>(cy) / h);
        const int dw = std::max(1, static_cast<int>(w * scale));
        const int dh = std::max(1, static_cast<int>(h * scale));
        gs_viewport_push();
        gs_projection_push();
        const bool previous = gs_set_linear_srgb(true);
        gs_ortho(0.0f, static_cast<float>(w), 0.0f, static_cast<float>(h), -100.0f, 100.0f);
        gs_set_viewport((static_cast<int>(cx) - dw) / 2, (static_cast<int>(cy) - dh) / 2, dw, dh);
        obs_source_video_render(source);
        gs_set_linear_srgb(previous);
        gs_projection_pop();
        gs_viewport_pop();
    }
};

// One controller per actual OBS source Properties dialog. It temporarily
// replaces just the original preview in that dialog's frame. The original
// OBS display stays alive so OBS's normal Cleanup() remains valid.
class PreviewController final : public QObject {
public:
    PreviewController(QDialog *dialog, QDialogButtonBox *box)
        : QObject(dialog), dialog_(dialog), box_(box) {
        setObjectName(QStringLiteral("regionCapturePreviewController"));
        timer_.setInterval(120);
        connect(&timer_, &QTimer::timeout, this, [this] {
            if (!active()) return;
            if (!keyboard_armed_ && !(GetAsyncKeyState(VK_RETURN) & 0x8000))
                keyboard_armed_ = true;
            if (display_) {
                if (callbacks_.refresh) callbacks_.refresh(callbacks_.user, display_->source());
                display_->sync_display();
            }
        });
        connect(dialog, &QDialog::finished, this, [this] { discard(true); });
    }

    ~PreviewController() override {
        // The parent is being destroyed: don't manipulate its widgets.
        timer_.stop();
        if (active() && callbacks_.dispose) callbacks_.dispose(callbacks_.user);
    }

    // OBS 32.0.4 connects this exact auto-slot to buttonBox.clicked.
    // Disconnect only that connection, then forward the same button to
    // the existing OBS slot AFTER validation/commit. All other roles and
    // normal undo, save, cancel and reset handling remain with OBS.
    bool install() {
        if (!dialog_ || !box_ ||
            dialog_->metaObject()->indexOfSlot("on_buttonBox_clicked(QAbstractButton*)") < 0)
            return false;
        if (!QObject::disconnect(box_.data(), SIGNAL(clicked(QAbstractButton*)),
                                 dialog_.data(), SLOT(on_buttonBox_clicked(QAbstractButton*))))
            return false;
        connect(box_.data(), &QDialogButtonBox::clicked, this,
                [this](QAbstractButton *button) { clicked(button); });
        return true;
    }

    bool stage(obs_source_t *preview, const QString &caption, PropertiesPreviewCallbacks callbacks) {
        if (!dialog_ || !box_ || !dialog_->isVisible() || !callbacks.commit || !callbacks.dispose) return false;
        auto *frame = dialog_->findChild<QFrame *>(QStringLiteral("previewFrame"));
        auto *layout = frame ? qobject_cast<QBoxLayout *>(frame->layout()) : nullptr;
        auto *native = frame ? frame->findChild<QWidget *>(QStringLiteral("preview")) : nullptr;
        if (!layout || !native || !native->inherits("OBSQTDisplay")) return false;

        // Construct the new private display before dropping an older pending
        // selection; failure must leave the old candidate/output unchanged.
        auto *pane = new QWidget(frame);
        pane->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        pane->resize(native->size());
        auto *column = new QVBoxLayout(pane);
        column->setContentsMargins(0, 0, 0, 0);
        column->setSpacing(3);
        auto *label = new QLabel(caption, pane);
        label->setWordWrap(true);
        label->setStyleSheet(QStringLiteral("background-color:#5f6974;color:#fff;padding:5px 8px;"));
        column->addWidget(label);
        auto *surface = new CandidateDisplay(pane, preview);
        column->addWidget(surface, 1);
        column->activate();
        if (!surface->initialize()) {
            delete pane;
            return false;
        }

        discard(true);
        native_ = native;
        pane_ = pane;
        display_ = surface;
        callbacks_ = callbacks;
        keyboard_armed_ = !(GetAsyncKeyState(VK_RETURN) & 0x8000);
        native->hide();
        layout->insertWidget(0, pane, 1);
        pane->show();
        surface->sync_display();

        // Defaults would reset the live source independently of the staged
        // candidate. Clear Selection or Cancel can discard it explicitly.
        if (auto *reset = box_->button(QDialogButtonBox::RestoreDefaults)) {
            reset_was_enabled_ = reset->isEnabled();
            reset->setEnabled(false);
        }
        timer_.start();
        dialog_->raise();
        dialog_->activateWindow();
        return true;
    }

    void discard(bool restore_preview) {
        if (!active()) return;
        timer_.stop();
        auto old = callbacks_;
        callbacks_ = {};
        if (pane_) delete pane_.data();
        pane_.clear();
        display_.clear();
        if (restore_preview && native_) native_->show();
        native_.clear();
        if (box_) {
            if (auto *reset = box_->button(QDialogButtonBox::RestoreDefaults))
                reset->setEnabled(reset_was_enabled_);
        }
        if (old.dispose) old.dispose(old.user);
    }

private:
    QPointer<QDialog> dialog_;
    QPointer<QDialogButtonBox> box_;
    QPointer<QWidget> native_, pane_;
    QPointer<CandidateDisplay> display_;
    PropertiesPreviewCallbacks callbacks_{};
    QTimer timer_;
    bool keyboard_armed_ = true;
    bool reset_was_enabled_ = true;
    bool committing_ = false;

    bool active() const { return callbacks_.dispose != nullptr; }
    void clicked(QAbstractButton *button) {
        if (!dialog_ || !box_ || !button || committing_) return;
        const auto role = box_->buttonRole(button);
        if (active() && role == QDialogButtonBox::AcceptRole) {
            // Enter used in the drag overlay must not also accept Properties.
            if (!keyboard_armed_) return;
            committing_ = true;
            QPointer<PreviewController> guard(this);
            const bool accepted = callbacks_.commit(callbacks_.user);
            if (!guard) return; // a nested error dialog may run the event loop
            committing_ = false;
            if (!accepted) return; // invalid candidate: keep Properties open
            discard(true);
        } else if (active() && role == QDialogButtonBox::RejectRole) {
            discard(true);
        } else if (active() && role == QDialogButtonBox::ResetRole) {
            return;
        }
        if (dialog_)
            QMetaObject::invokeMethod(dialog_.data(), "on_buttonBox_clicked", Qt::DirectConnection,
                                      Q_ARG(QAbstractButton *, button));
        // The OBS slot can close/drop the dialog. Don't touch members here.
    }
};

PreviewController *controller(QDialog *dialog) {
    if (!dialog) return nullptr;
    return dynamic_cast<PreviewController *>(dialog->findChild<QObject *>(
        QStringLiteral("regionCapturePreviewController"), Qt::FindDirectChildrenOnly));
}

} // namespace

bool stage_region_properties_preview(const QPointer<QDialog> &dialog,
                                     obs_source_t *preview, const QString &caption,
                                     PropertiesPreviewCallbacks callbacks) {
    if (!dialog || !preview || !dialog->isVisible() ||
        !dialog->inherits("OBSBasicProperties") ||
        dialog->objectName() != QStringLiteral("OBSBasicProperties")) return false;
    auto *box = dialog->findChild<QDialogButtonBox *>(QStringLiteral("buttonBox"));
    if (!box || !box->button(QDialogButtonBox::Ok)) return false;
    auto *existing = controller(dialog.data());
    if (!existing) {
        existing = new PreviewController(dialog.data(), box);
        if (!existing->install()) {
            delete existing;
            return false;
        }
    }
    return existing->stage(preview, caption, callbacks);
}

void discard_region_properties_preview(const QPointer<QDialog> &dialog) {
    if (auto *existing = controller(dialog.data())) existing->discard(true);
}
