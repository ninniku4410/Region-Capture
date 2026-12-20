// Region Capture - OBS Studio plugin
// Copyright (C) 2026 ninniku4410
// SPDX-License-Identifier: GPL-2.0-or-later
#include "properties-dialog.h"

#include <obs-module.h>
#include <QApplication>
#include <QBoxLayout>
#include <QCheckBox>
#include <QDialogButtonBox>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QThread>
#include <QTimer>
#include <QVariant>

namespace {

bool on_gui_thread() {
    const auto *app = QCoreApplication::instance();
    return app && !QCoreApplication::closingDown() &&
           qobject_cast<QApplication *>(QCoreApplication::instance()) &&
           QThread::currentThread() == app->thread();
}

QDialog *native_properties(QWidget *widget) {
    // These identifiers are from OBS 32's OBSBasicProperties.ui/.hpp.
    // Do not rely on translated window titles or style other OBS dialogs.
    auto *dialog = qobject_cast<QDialog *>(widget);
    if (!dialog || !dialog->inherits("OBSBasicProperties") ||
        dialog->objectName() != QStringLiteral("OBSBasicProperties")) return nullptr;
    return dialog;
}

QDialogButtonBox *native_button_box(QDialog *dialog) {
    return dialog ? dialog->findChild<QDialogButtonBox *>(QStringLiteral("buttonBox")) : nullptr;
}

bool region_controls_present(QDialog *dialog) {
    if (!native_properties(dialog)) return false;
    auto *form = dialog->findChild<QFrame *>(QStringLiteral("propertiesFrame"));
    auto *box = native_button_box(dialog);
    if (!form || !box || !box->button(QDialogButtonBox::Ok)) return false;

    // The property editor creates Qt controls from localized descriptions,
    // without exposing its private obs_source_t. Require this plugin's unique
    // combination of selection controls, inside the actual source form.
    bool immediate = false, select = false, clear = false;
    const auto immediate_label = QString::fromUtf8(obs_module_text("Property.ApplyImmediately"));
    const auto select_label = QString::fromUtf8(obs_module_text("Property.AutoSelect"));
    const auto clear_label = QString::fromUtf8(obs_module_text("Property.ClearSelection"));
    for (auto *check : form->findChildren<QCheckBox *>()) {
        if (check->text() == immediate_label) immediate = true;
    }
    for (auto *button : form->findChildren<QPushButton *>()) {
        if (button->text() == select_label) select = true;
        if (button->text() == clear_label) clear = true;
    }
    return immediate && select && clear;
}

void theme_dialog(QDialog *dialog) {
    if (!dialog || !dialog->isVisible() || !region_controls_present(dialog)) return;
    if (dialog->property("regionCaptureThemeApplied").toBool()) return;
    dialog->setProperty("regionCaptureThemeApplied", true);

    // A noticeably lighter neutral charcoal than OBS's default near-black.
    // A local sheet is inherited by this form's controls, not the application.
    // Leave check/arrow icons to the OBS theme and preserve warning colors.
    dialog->setStyleSheet(dialog->styleSheet() + QStringLiteral(R"QSS(
QDialog#OBSBasicProperties { background-color: #41464c; color: #f3f4f5; }
QFrame#propertiesFrame, QWidget#PropertiesContainer,
QFrame#propertiesFrame QScrollArea, QFrame#propertiesFrame QScrollArea > QWidget > QWidget {
    background-color: #41464c; color: #f3f4f5;
}
QFrame#propertiesFrame QLabel, QFrame#propertiesFrame QCheckBox {
    color: #f3f4f5; background-color: transparent;
}
QFrame#propertiesFrame QLabel[class="text-warning"] { color: #ffe1a3; }
QFrame#propertiesFrame QLabel[class="text-danger"] { color: #ffc2b5; }
QFrame#propertiesFrame QLineEdit, QFrame#propertiesFrame QSpinBox,
QFrame#propertiesFrame QDoubleSpinBox, QFrame#propertiesFrame QComboBox,
QFrame#propertiesFrame QAbstractItemView {
    background-color: #30353a; color: #f3f4f5;
    border: 1px solid #79818b; border-radius: 4px;
    selection-background-color: #657d91; selection-color: white;
}
QFrame#propertiesFrame QPushButton, QDialogButtonBox#buttonBox QPushButton {
    background-color: #606871; color: #ffffff;
    border: 1px solid #818a94; border-radius: 4px;
    padding: 5px 12px;
}
QFrame#propertiesFrame QPushButton:hover, QDialogButtonBox#buttonBox QPushButton:hover {
    background-color: #75818d;
}
QFrame#propertiesFrame QPushButton:pressed, QDialogButtonBox#buttonBox QPushButton:pressed {
    background-color: #48505a;
}
QFrame#propertiesFrame QPushButton:disabled, QDialogButtonBox#buttonBox QPushButton:disabled {
    background-color: #484d53; color: #b8bec4;
}
QDialogButtonBox#buttonBox QPushButton:default {
    background-color: #536e82; border: 1px solid #a9c7dc;
}
QFrame#propertiesFrame QPushButton:focus, QDialogButtonBox#buttonBox QPushButton:focus,
QFrame#propertiesFrame QLineEdit:focus, QFrame#propertiesFrame QSpinBox:focus,
QFrame#propertiesFrame QComboBox:focus { border: 1px solid #b4d9ee; }
QFrame#previewFrame { background-color: #8595a3; }
QLabel#regionCapturePropertiesHeader {
    background-color: #5f6974; color: #ffffff;
    border-radius: 4px; padding: 8px 12px; font-weight: bold;
}
)QSS"));

    // A visible caption/frame distinguish properties from the live canvas
    // even when the actual captured image fills the preview completely.
    if (auto *layout = qobject_cast<QBoxLayout *>(dialog->layout())) {
        auto *header = new QLabel(QString::fromUtf8(obs_module_text("Property.DialogHeader")), dialog);
        header->setObjectName(QStringLiteral("regionCapturePropertiesHeader"));
        header->setWordWrap(true);
        layout->insertWidget(0, header);
    }
    if (auto *frame = dialog->findChild<QFrame *>(QStringLiteral("previewFrame"))) {
        if (auto *layout = frame->layout()) layout->setContentsMargins(4, 4, 4, 4);
    }
}

} // namespace

void schedule_region_properties_theme() {
    if (!on_gui_thread()) return;
    // OBSPropertiesView reloads and builds its actual controls after the
    // source's get_properties callback. Defer until construction completes.
    // The dialog is the timer context: destruction cancels the callback.
    for (auto *widget : QApplication::topLevelWidgets()) {
        auto *dialog = native_properties(widget);
        if (!dialog || dialog->property("regionCaptureThemeApplied").toBool()) continue;
        QTimer::singleShot(0, dialog, [guard = QPointer<QDialog>(dialog)] {
            if (guard) theme_dialog(guard.data());
        });
    }
}

QPointer<QDialog> active_region_properties_dialog(WId native_window) {
    if (!on_gui_thread()) return {};
    // Prefer the exact, same-process HWND captured at button-click. Qt's
    // active-window cache can be behind native focus. Never substitute a
    // different properties dialog when both handles are known.
    auto *dialog = native_window ? native_properties(QWidget::find(native_window)) : nullptr;
    if (!dialog) {
        auto *active = native_properties(QApplication::activeWindow());
        if (active && (!native_window || active->winId() == native_window)) dialog = active;
    }
    if (!dialog || !dialog->isVisible() || !region_controls_present(dialog)) return {};
    theme_dialog(dialog);
    return QPointer<QDialog>(dialog);
}

bool accept_region_properties_dialog(const QPointer<QDialog> &dialog) {
    if (!on_gui_thread() || !dialog || !dialog->isVisible() ||
        !region_controls_present(dialog.data())) return false;
    auto *box = native_button_box(dialog.data());
    auto *ok = box->button(QDialogButtonBox::Ok);
    if (!ok || !ok->isEnabled() || !ok->isVisibleTo(dialog.data())) return false;
    // OBSBasicProperties::on_buttonBox_clicked(AcceptRole) records undo/redo,
    // marks acceptClicked, closes the dialog and saves through OBS's normal
    // lifetime. Calling close()/accept() directly bypasses that pathway.
    ok->click();
    return !dialog || !dialog->isVisible();
}
