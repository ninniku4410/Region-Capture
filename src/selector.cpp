// Region Capture - OBS Studio plugin
// Copyright (C) 2026 ninniku4410
// SPDX-License-Identifier: GPL-2.0-or-later
#include "selector.h"
#include <windowsx.h>
#include <dwmapi.h>
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>

namespace {
constexpr wchar_t kWindowClass[] = L"OBSRegionCaptureSelector_V1";
constexpr int kMinSize = 32;
constexpr int kGrip = 9;
constexpr int kButtonRadius = 15;
constexpr UINT kLeft = 1, kTop = 2, kRight = 4, kBottom = 8, kMove = 16;

struct Overlay {
    HWND hwnd{};
    int screen_x{}, screen_y{}, width{}, height{};
    RECT box{};   // client coordinates
    RECT original{};
    POINT anchor{};
    bool has_box = false;
    bool yellow = false;
    bool dragging = false;
    UINT drag_mode = 0;
    DWORD last_draw = 0;
    SelectorFinished finished{};
    AutoSelectorFinished auto_finished{};
    bool auto_mode = false;
    HWND selected_window = nullptr;
    RECT selected_client{}; // screen pixels
    void *user{};
    std::wstring instruction, ready, cancel, hint;
    // Work area (screen minus taskbar) of the monitor the mouse was on when
    // selection started, in client coordinates. The instruction panel is
    // placed here so it is never drawn where no monitor exists.
    RECT banner_area{};
    // Drawing surface kept for the whole selection. It is created once and
    // later redraws touch only the pixels that changed, instead of
    // allocating, filling and uploading a full virtual-screen bitmap on
    // every mouse move (66 MB per frame with two 4K monitors).
    HDC canvas_dc = nullptr;
    HBITMAP canvas_bitmap = nullptr;
    HGDIOBJ canvas_previous = nullptr;
    uint32_t *bits = nullptr;
    RECT drawn{}; // box/button area drawn last time (client coordinates)
    ~Overlay() {
        if (canvas_dc) {
            if (canvas_previous) SelectObject(canvas_dc, canvas_previous);
            DeleteDC(canvas_dc);
        }
        if (canvas_bitmap) DeleteObject(canvas_bitmap);
    }
};
Overlay *g_overlay = nullptr;

int clampi(int v, int lo, int hi) { return std::max(lo, std::min(v, hi)); }
int rect_w(const RECT &r) { return r.right - r.left; }
int rect_h(const RECT &r) { return r.bottom - r.top; }
bool inside(const RECT &r, POINT p) { return p.x >= r.left && p.x < r.right && p.y >= r.top && p.y < r.bottom; }

RECT banner_rect(const Overlay *o);

// Visible part of the monitor that shows most of the rectangle: its work
// area (taskbar excluded), in overlay client coordinates.
RECT visible_area(const Overlay *o, const RECT &client_rect) {
    RECT all{0, 0, o->width, o->height};
    RECT on_screen{client_rect.left + o->screen_x, client_rect.top + o->screen_y,
                   client_rect.right + o->screen_x, client_rect.bottom + o->screen_y};
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    HMONITOR monitor = MonitorFromRect(&on_screen, MONITOR_DEFAULTTONEAREST);
    if (!monitor || !GetMonitorInfoW(monitor, &info)) return all;
    RECT work{info.rcWork.left - o->screen_x, info.rcWork.top - o->screen_y,
              info.rcWork.right - o->screen_x, info.rcWork.bottom - o->screen_y};
    RECT area{};
    return IntersectRect(&area, &all, &work) ? area : all;
}

// OK/Cancel icon positions. Preferred: just above the box's top-right corner
// (as before), else just below it. When neither fits on the visible screen,
// e.g. a full-screen selection, the icons go inside the box's top-right
// corner. They always stay on a real monitor, off the taskbar and clear of
// the instruction panel.
void button_centers(const Overlay *o, POINT *ok, POINT *cancel) {
    const RECT a = visible_area(o, o->box);
    const int gap = 21;                  // distance from the box edge
    const int pad = kButtonRadius + 5;   // keep icons fully visible
    const int spacing = 41;              // between OK and Cancel
    int y;
    if (o->box.top - gap - kButtonRadius >= a.top + 2) y = o->box.top - gap;
    else if (o->box.bottom + gap + kButtonRadius <= a.bottom - 2) y = o->box.bottom + gap;
    else y = std::max(o->box.top, a.top) + pad;
    int ok_x = clampi(o->box.right - 18, a.left + pad, a.right - pad);
    int cancel_x = ok_x - spacing;
    if (cancel_x < a.left + pad) cancel_x = clampi(ok_x + spacing, a.left + pad, a.right - pad);
    // Do not hide the icons under the instruction panel.
    const RECT banner = banner_rect(o);
    const int lo = std::min(ok_x, cancel_x) - kButtonRadius, hi = std::max(ok_x, cancel_x) + kButtonRadius;
    if (y + kButtonRadius >= banner.top && y - kButtonRadius <= banner.bottom &&
        hi >= banner.left && lo <= banner.right)
        y = banner.bottom + pad;
    y = clampi(y, a.top + pad, a.bottom - pad);
    if (ok) *ok = {ok_x, y};
    if (cancel) *cancel = {cancel_x, y};
}
POINT ok_center(const Overlay *o) { POINT p{}; button_centers(o, &p, nullptr); return p; }
POINT cancel_center(const Overlay *o) { POINT p{}; button_centers(o, nullptr, &p); return p; }
bool point_is_near(POINT a, POINT b) { int dx = a.x - b.x, dy = a.y - b.y; return dx * dx + dy * dy <= 18 * 18; }

UINT hit_mode(const Overlay *o, POINT p) {
    if (!o->has_box) return 0;
    const RECT &r = o->box;
    if (p.x < r.left - kGrip || p.x > r.right + kGrip ||
        p.y < r.top - kGrip || p.y > r.bottom + kGrip) return 0;
    UINT edges = 0;
    if (std::abs(p.x - r.left) <= kGrip) edges |= kLeft;
    if (std::abs(p.x - r.right) <= kGrip) edges |= kRight;
    if (std::abs(p.y - r.top) <= kGrip) edges |= kTop;
    if (std::abs(p.y - r.bottom) <= kGrip) edges |= kBottom;
    if (edges) return edges;
    return inside(r, p) ? kMove : 0;
}

void pixel_rect(uint32_t *pixels, int sw, int sh, int l, int t, int r, int b, uint32_t argb) {
    l = clampi(l, 0, sw); r = clampi(r, 0, sw);
    t = clampi(t, 0, sh); b = clampi(b, 0, sh);
    if (r <= l || b <= t) return;
    for (int y = t; y < b; ++y) {
        uint32_t *row = pixels + static_cast<size_t>(y) * sw;
        std::fill(row + l, row + r, argb);
    }
}


RECT banner_rect(const Overlay *o) {
    RECT a = o->banner_area;
    if (IsRectEmpty(&a)) a = {0, 0, o->width, o->height};
    const int margin = (a.right - a.left) >= 480 ? 20 : 5;
    const int left = a.left + margin;
    const int right = std::max(left + 1, std::min(static_cast<int>(a.right) - margin, left + 720));
    const int top = static_cast<int>(a.top) + 18;
    return {left, top, right, top + 76};
}
RECT banner_cancel_rect(const Overlay *o) {
    RECT r = banner_rect(o);
    return {std::max(r.left, r.right - 122), r.top + 16,
            r.right - 12, r.top + 57};
}
void draw_banner(uint32_t *bits, Overlay *o, HDC mem) {
    const RECT bar = banner_rect(o);
    const RECT btn = banner_cancel_rect(o);
    // Neutral charcoal, coordinated with OBS's dark interface.
    pixel_rect(bits, o->width, o->height, bar.left, bar.top, bar.right, bar.bottom, 0xFF2B2B2E);
    pixel_rect(bits, o->width, o->height, btn.left, btn.top, btn.right, btn.bottom, 0xFF47474C);
    // Render on the DIB via GDI; restore premultiplied-alpha opacity afterward.
    const HFONT font = CreateFontW(-17, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                   DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                   CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HGDIOBJ prior_font = font ? SelectObject(mem, font) : nullptr;
    SetBkMode(mem, TRANSPARENT);
    SetTextColor(mem, RGB(241, 241, 243));
    RECT title{bar.left + 15, bar.top + 7, std::max(bar.left + 16, btn.left - 8), bar.top + 37};
    const std::wstring &headline = o->has_box && !o->yellow ? o->ready : o->instruction;
    DrawTextW(mem, headline.c_str(), -1, &title, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
    if (font) {
        HFONT old = static_cast<HFONT>(SelectObject(mem, prior_font));
        DeleteObject(old);
    }
    const HFONT small_font = CreateFontW(-14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                    CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HGDIOBJ prior_small = small_font ? SelectObject(mem, small_font) : nullptr;
    SetTextColor(mem, RGB(203, 203, 208));
    RECT detail{bar.left + 15, bar.top + 42, std::max(bar.left + 16, btn.left - 8), bar.bottom - 7};
    DrawTextW(mem, o->hint.c_str(), -1, &detail, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
    SetTextColor(mem, RGB(255, 255, 255));
    RECT cancel_text = btn;
    DrawTextW(mem, o->cancel.c_str(), -1, &cancel_text,
              DT_SINGLELINE | DT_CENTER | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
    if (small_font) {
        HFONT old = static_cast<HFONT>(SelectObject(mem, prior_small));
        DeleteObject(old);
    }
    for (int y = std::max(0L, bar.top); y < std::min(static_cast<LONG>(o->height), bar.bottom); ++y) {
        for (int x = std::max(0L, bar.left); x < std::min(static_cast<LONG>(o->width), bar.right); ++x) {
            auto &pixel = bits[static_cast<size_t>(y) * o->width + x];
            // An opaque panel keeps GDI text legible on bright target windows.
            pixel = (pixel & 0x00FFFFFFu) | 0xFF000000u;
        }
    }
}

void line(uint32_t *p, int w, int h, int x0, int y0, int x1, int y1, uint32_t color) {
    int dx = std::abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -std::abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    while (true) {
        if (x0 >= 0 && x0 < w && y0 >= 0 && y0 < h)
            p[static_cast<size_t>(y0) * w + x0] = color;
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

void circle(uint32_t *p, int w, int h, POINT c, uint32_t color) {
    for (int yy = -kButtonRadius; yy <= kButtonRadius; ++yy) {
        for (int xx = -kButtonRadius; xx <= kButtonRadius; ++xx) {
            if (xx * xx + yy * yy <= kButtonRadius * kButtonRadius) {
                int x = c.x + xx, y = c.y + yy;
                if (x >= 0 && x < w && y >= 0 && y < h)
                    p[static_cast<size_t>(y) * w + x] = color;
            }
        }
    }
}

void draw_button_icons(uint32_t *bits, const Overlay *o) {
    auto yes = ok_center(o), no = cancel_center(o);
    circle(bits, o->width, o->height, yes, 0xFF528F70);
    circle(bits, o->width, o->height, no, 0xFF9B6D66);
    // Tick mark, 2px lines
    for (int i = 0; i < 2; ++i) {
        line(bits, o->width, o->height, yes.x - 8, yes.y + i,
             yes.x - 2, yes.y + 6 + i, 0xFFFFFFFF);
        line(bits, o->width, o->height, yes.x - 2, yes.y + 6 + i,
             yes.x + 9, yes.y - 7 + i, 0xFFFFFFFF);
    }
    // X
    for (int i = 0; i < 2; ++i) {
        line(bits, o->width, o->height, no.x - 6, no.y - 6 + i,
             no.x + 6, no.y + 6 + i, 0xFFFFFFFF);
        line(bits, o->width, o->height, no.x - 6, no.y + 6 + i,
             no.x + 6, no.y - 6 + i, 0xFFFFFFFF);
    }
}

// Enumerate real top-level windows in z-order. Never select OBS itself,
// the overlay, shell/desktop, tool windows, or an obscured window.
struct WindowHit { POINT screen; HWND overlay; HWND found = nullptr; RECT client{}; };
BOOL CALLBACK find_under_overlay(HWND hwnd, LPARAM opaque) {
    auto *hit = reinterpret_cast<WindowHit *>(opaque);
    if (hwnd == hit->overlay || !IsWindowVisible(hwnd) || IsIconic(hwnd)) return TRUE;

    // CRITICAL: EnumWindows walks ALL top-level windows in Z-order.  In v0.4.1
    // a visible OBS window or taskbar stopped enumeration even when it was on
    // a different monitor, so selection silently failed on the target app.
    // Only a window actually covering this click can accept or block it.
    RECT frame{};
    if (!GetWindowRect(hwnd, &frame) || !PtInRect(&frame, hit->screen)) return TRUE;
    // A cloaked window (another virtual desktop, a suspended UWP app) is
    // invisible to the user. Look through it to the window actually shown,
    // so a hidden window is never selected by mistake.
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked)
        return TRUE;

    DWORD process_id = 0;
    GetWindowThreadProcessId(hwnd, &process_id);
    // If OBS, an unknown process, a desktop/taskbar or an uncapturable popup
    // covers the click, fail closed. Do not pick some unrelated window behind.
    if (!process_id || process_id == GetCurrentProcessId()) return FALSE;
    wchar_t cls[256]{};
    GetClassNameW(hwnd, cls, 256);
    if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") ||
        !wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd"))
        return FALSE;
    if ((GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) ||
        (GetWindowLongPtrW(hwnd, GWL_STYLE) & WS_CHILD))
        return FALSE;
    wchar_t title[1024]{};
    if (!GetWindowTextW(hwnd, title, 1024)) return FALSE;
    RECT client_local{};
    if (!GetClientRect(hwnd, &client_local)) return FALSE;
    POINT tl{client_local.left, client_local.top};
    POINT br{client_local.right, client_local.bottom};
    if (!ClientToScreen(hwnd, &tl) || !ClientToScreen(hwnd, &br)) return FALSE;
    RECT client{tl.x, tl.y, br.x, br.y};
    if (client.right - client.left < kMinSize || client.bottom - client.top < kMinSize ||
        !PtInRect(&client, hit->screen)) return FALSE;
    hit->found = hwnd;
    hit->client = client;
    return FALSE;
}

RECT drag_limits(const Overlay *o) {
    if (!o->auto_mode || !o->selected_window)
        return {0, 0, o->width - 1, o->height - 1};
    return {std::max(0, static_cast<int>(o->selected_client.left - o->screen_x)),
            std::max(0, static_cast<int>(o->selected_client.top - o->screen_y)),
            std::min(o->width - 1, static_cast<int>(o->selected_client.right - o->screen_x)),
            std::min(o->height - 1, static_cast<int>(o->selected_client.bottom - o->screen_y))};
}

// Area covered by the selection box, its dashed edge and the OK/Cancel icons.
RECT content_rect(const Overlay *o) {
    RECT area{};
    if (!o->has_box) return area;
    const RECT &r = o->box;
    area = {r.left - 2, r.top - 2, r.right + 3, r.bottom + 3};
    if (!o->yellow) {
        const int m = kButtonRadius + 2;
        for (POINT c : {ok_center(o), cancel_center(o)}) {
            RECT b{c.x - m, c.y - m, c.x + m + 1, c.y + m + 1};
            UnionRect(&area, &area, &b);
        }
    }
    RECT all{0, 0, o->width, o->height};
    IntersectRect(&area, &area, &all);
    return area;
}

bool ensure_canvas(Overlay *o, HDC screen) {
    if (o->bits) return true;
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = o->width;
    bmi.bmiHeader.biHeight = -o->height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    uint32_t *bits = nullptr;
    HDC mem = CreateCompatibleDC(screen);
    if (!mem) return false;
    HBITMAP bitmap = CreateDIBSection(screen, &bmi, DIB_RGB_COLORS,
                                      reinterpret_cast<void **>(&bits), nullptr, 0);
    if (!bitmap || !bits) {
        if (bitmap) DeleteObject(bitmap);
        DeleteDC(mem);
        return false;
    }
    o->canvas_dc = mem;
    o->canvas_bitmap = bitmap;
    o->canvas_previous = SelectObject(mem, bitmap);
    o->bits = bits;
    // Alpha 1: the whole selector accepts pointer events without darkening desktop.
    std::fill(bits, bits + static_cast<size_t>(o->width) * o->height, 0x01000000);
    return true;
}

void redraw(Overlay *o, bool force = false) {
    if (!o || !o->hwnd) return;
    DWORD tick = GetTickCount();
    if (!force && tick - o->last_draw < 15) return;
    o->last_draw = tick;

    HDC screen = GetDC(nullptr);
    if (!screen) return;
    const bool first = !o->bits;
    if (!ensure_canvas(o, screen)) { ReleaseDC(nullptr, screen); return; }
    uint32_t *bits = o->bits;
    HDC mem = o->canvas_dc;

    // Erase what was drawn last time, then draw the current state.
    const RECT previous = o->drawn;
    pixel_rect(bits, o->width, o->height, previous.left, previous.top,
               previous.right, previous.bottom, 0x01000000);
    const RECT current = content_rect(o);
    if (o->has_box) {
        const RECT &r = o->box;
        pixel_rect(bits, o->width, o->height, r.left, r.top, r.right, r.bottom,
                   o->yellow ? 0x18A0A6AA : 0x2499BFA6);
        uint32_t edge = o->yellow ? 0xFFC6A65C : 0xFF669C7A;
        for (int x = r.left; x <= r.right; ++x) {
            if (!o->yellow || ((x - r.left) / 7) % 2 == 0) {
                pixel_rect(bits, o->width, o->height, x, r.top - 1, x + 1, r.top + 2, edge);
                pixel_rect(bits, o->width, o->height, x, r.bottom - 1, x + 1, r.bottom + 2, edge);
            }
        }
        for (int y = r.top; y <= r.bottom; ++y) {
            if (!o->yellow || ((y - r.top) / 7) % 2 == 0) {
                pixel_rect(bits, o->width, o->height, r.left - 1, y, r.left + 2, y + 1, edge);
                pixel_rect(bits, o->width, o->height, r.right - 1, y, r.right + 2, y + 1, edge);
            }
        }
        if (!o->yellow) draw_button_icons(bits, o);
    }
    draw_banner(bits, o, mem);
    o->drawn = current;
    GdiFlush(); // finish GDI text drawing before the pixels are handed over

    // Hand Windows only the changed area (old + new box, and the banner).
    RECT dirty{};
    RECT banner = banner_rect(o);
    UnionRect(&dirty, &previous, &current);
    UnionRect(&dirty, &dirty, &banner);
    RECT all{0, 0, o->width, o->height};
    IntersectRect(&dirty, &dirty, &all);

    SIZE size{o->width, o->height};
    POINT destination{o->screen_x, o->screen_y};
    POINT origin{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    bool updated = false;
    if (!first && !IsRectEmpty(&dirty)) {
        UPDATELAYEREDWINDOWINFO info{};
        info.cbSize = sizeof(info);
        info.hdcDst = screen;
        info.pptDst = &destination;
        info.psize = &size;
        info.hdcSrc = mem;
        info.pptSrc = &origin;
        info.pblend = &blend;
        info.dwFlags = ULW_ALPHA;
        info.prcDirty = &dirty;
        updated = UpdateLayeredWindowIndirect(o->hwnd, &info) != FALSE;
    }
    // First frame, or if the partial update is refused: upload everything.
    if (!updated)
        UpdateLayeredWindow(o->hwnd, screen, &destination, &size, mem, &origin, 0, &blend, ULW_ALPHA);
    ReleaseDC(nullptr, screen);
}

void finish(Overlay *o, bool accepted) {
    if (!o || o != g_overlay) return;
    RECT region{};
    if (accepted && o->has_box) {
        region = {o->box.left + o->screen_x, o->box.top + o->screen_y,
                  o->box.right + o->screen_x, o->box.bottom + o->screen_y};
    }
    SelectorFinished callback = o->finished;
    AutoSelectorFinished auto_callback = o->auto_finished;
    HWND selected_window = o->selected_window;
    RECT selected_client = o->selected_client;
    void *user = o->user;
    g_overlay = nullptr;
    if (GetCapture() == o->hwnd) ReleaseCapture();
    if (o->hwnd) DestroyWindow(o->hwnd);
    delete o;
    if (auto_callback) auto_callback(user, accepted, region, selected_window, selected_client);
    else if (callback) callback(user, accepted, region);
}

void drag_to(Overlay *o, POINT p) {
    RECT limits = drag_limits(o);
    p.x = clampi(p.x, limits.left, limits.right);
    p.y = clampi(p.y, limits.top, limits.bottom);
    if (o->drag_mode == 0) {
        o->box = {std::min(o->anchor.x, p.x), std::min(o->anchor.y, p.y),
                  std::max(o->anchor.x, p.x), std::max(o->anchor.y, p.y)};
        o->has_box = true;
        o->yellow = true;
    } else if (o->drag_mode == kMove) {
        int dx = p.x - o->anchor.x, dy = p.y - o->anchor.y;
        int l = clampi(o->original.left + dx, limits.left, limits.right - rect_w(o->original));
        int t = clampi(o->original.top + dy, limits.top, limits.bottom - rect_h(o->original));
        o->box = {l, t, l + rect_w(o->original), t + rect_h(o->original)};
    } else {
        RECT r = o->original;
        if (o->drag_mode & kLeft) r.left = clampi(p.x, limits.left, r.right - kMinSize);
        if (o->drag_mode & kRight) r.right = clampi(p.x, r.left + kMinSize, limits.right);
        if (o->drag_mode & kTop) r.top = clampi(p.y, limits.top, r.bottom - kMinSize);
        if (o->drag_mode & kBottom) r.bottom = clampi(p.y, r.top + kMinSize, limits.bottom);
        o->box = r;
    }
    redraw(o);
}

LRESULT CALLBACK wndproc(HWND hwnd, UINT message, WPARAM wp, LPARAM lp) {
    auto *o = reinterpret_cast<Overlay *>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (message == WM_NCCREATE) {
        auto *create = reinterpret_cast<CREATESTRUCTW *>(lp);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(create->lpCreateParams));
        return TRUE;
    }
    if (!o) return DefWindowProcW(hwnd, message, wp, lp);
    switch (message) {
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: {
        PAINTSTRUCT ps{};
        BeginPaint(hwnd, &ps);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_KEYDOWN:
        if (wp == VK_ESCAPE) { finish(o, false); return 0; }
        if (wp == VK_RETURN && o->has_box && !o->yellow) { finish(o, true); return 0; }
        return 0;
    case WM_RBUTTONDOWN:
        finish(o, false);
        return 0;
    case WM_LBUTTONDOWN: {
        POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        if (inside(banner_cancel_rect(o), p)) { finish(o, false); return 0; }
        if (inside(banner_rect(o), p)) return 0;
        if (o->has_box && !o->yellow) {
            if (point_is_near(p, cancel_center(o))) {
                finish(o, false);
                return 0;
            }
            if (point_is_near(p, ok_center(o))) { finish(o, true); return 0; }
        }
        if (o->auto_mode && !o->selected_window) {
            WindowHit hit{{p.x + o->screen_x, p.y + o->screen_y}, hwnd};
            EnumWindows(find_under_overlay, reinterpret_cast<LPARAM>(&hit));
            if (!hit.found) { MessageBeep(MB_ICONWARNING); return 0; }
            o->selected_window = hit.found;
            o->selected_client = hit.client;
        }
        RECT limits = drag_limits(o);
        p.x = clampi(p.x, limits.left, limits.right);
        p.y = clampi(p.y, limits.top, limits.bottom);
        o->anchor = p;
        o->original = o->box;
        o->drag_mode = hit_mode(o, p);
        o->dragging = true;
        SetCapture(hwnd);
        if (o->drag_mode == 0) {
            o->box = {p.x, p.y, p.x, p.y};
            o->has_box = true;
            o->yellow = true;
            redraw(o, true);
        }
        return 0;
    }
    case WM_MOUSEMOVE:
        if (o->dragging) drag_to(o, {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)});
        return 0;
    case WM_LBUTTONUP:
        if (o->dragging) {
            if (GetCapture() == hwnd) ReleaseCapture();
            o->dragging = false;
            drag_to(o, {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)});
            if (rect_w(o->box) >= kMinSize && rect_h(o->box) >= kMinSize) {
                o->yellow = false;
            } else {
                o->has_box = false;
                o->yellow = false;
            }
            redraw(o, true);
        }
        return 0;
    case WM_SETCURSOR: {
        POINT p{}; GetCursorPos(&p); ScreenToClient(hwnd, &p);
        if (inside(banner_cancel_rect(o), p) ||
            (o->has_box && !o->yellow &&
             (point_is_near(p, ok_center(o)) || point_is_near(p, cancel_center(o))))) {
            SetCursor(LoadCursorW(nullptr, IDC_HAND)); return TRUE;
        }
        if (inside(banner_rect(o), p)) { SetCursor(LoadCursorW(nullptr, IDC_ARROW)); return TRUE; }
        UINT mode = hit_mode(o, p);
        LPCWSTR cursor = IDC_CROSS;
        if (mode == kMove) cursor = IDC_SIZEALL;
        else if ((mode & (kLeft | kRight)) && (mode & (kTop | kBottom))) {
            cursor = ((mode == (kLeft | kTop)) || (mode == (kRight | kBottom)))
                       ? IDC_SIZENWSE : IDC_SIZENESW;
        } else if (mode & (kLeft | kRight)) cursor = IDC_SIZEWE;
        else if (mode & (kTop | kBottom)) cursor = IDC_SIZENS;
        SetCursor(LoadCursorW(nullptr, cursor));
        return TRUE;
    }
    default: return DefWindowProcW(hwnd, message, wp, lp);
    }
}

} // namespace

static void selector_open_internal(void *user, RECT existing_screen_rect, RECT allowed_screen_rect,
                                   SelectorFinished finished, AutoSelectorFinished auto_finished,
                                   const wchar_t *instruction, const wchar_t *ready,
                                   const wchar_t *cancel, const wchar_t *hint) {
    if (g_overlay) finish(g_overlay, false);
    HINSTANCE inst = GetModuleHandleW(nullptr);
    static bool registered = false;
    if (!registered) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = wndproc;
        wc.hInstance = inst;
        wc.lpszClassName = kWindowClass;
        wc.hCursor = LoadCursorW(nullptr, IDC_CROSS);
        registered = RegisterClassExW(&wc) != 0 || GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
    }
    if (!registered) { if (auto_finished) auto_finished(user, false, {}, nullptr, {});
        else if (finished) finished(user, false, {}); return; }
    auto *o = new Overlay{};
    o->user = user;
    o->finished = finished;
    o->auto_finished = auto_finished;
    o->auto_mode = auto_finished != nullptr;
    o->instruction = instruction ? instruction : L"Select a region by dragging";
    o->ready = ready ? ready : L"Confirm selected region";
    o->cancel = cancel ? cancel : L"Cancel";
    o->hint = hint ? hint : L"Esc or right-click: Cancel";
    o->screen_x = allowed_screen_rect.left;
    o->screen_y = allowed_screen_rect.top;
    o->width = allowed_screen_rect.right - allowed_screen_rect.left;
    o->height = allowed_screen_rect.bottom - allowed_screen_rect.top;
    if (o->width < 64 || o->height < 64 ||
        static_cast<uint64_t>(o->width) * o->height > 40000000ULL) {
        delete o;
        if (auto_finished) auto_finished(user, false, {}, nullptr, {});
        else if (finished) finished(user, false, {});
        return;
    }
    if (existing_screen_rect.right - existing_screen_rect.left >= kMinSize &&
        existing_screen_rect.bottom - existing_screen_rect.top >= kMinSize) {
        o->box = {clampi(existing_screen_rect.left - o->screen_x, 0, o->width - 1),
                  clampi(existing_screen_rect.top - o->screen_y, 0, o->height - 1),
                  clampi(existing_screen_rect.right - o->screen_x, 0, o->width - 1),
                  clampi(existing_screen_rect.bottom - o->screen_y, 0, o->height - 1)};
        o->has_box = rect_w(o->box) >= kMinSize && rect_h(o->box) >= kMinSize;
    }
    {
        POINT cursor{};
        RECT here{};
        if (GetCursorPos(&cursor)) {
            here = {cursor.x - o->screen_x, cursor.y - o->screen_y,
                    cursor.x - o->screen_x + 1, cursor.y - o->screen_y + 1};
        } else {
            here = {-o->screen_x, -o->screen_y, -o->screen_x + 1, -o->screen_y + 1}; // primary
        }
        o->banner_area = visible_area(o, here);
    }
    o->hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
                              kWindowClass, L"Region Capture Selector",
                              WS_POPUP, o->screen_x, o->screen_y,
                              o->width, o->height, nullptr, nullptr, inst, o);
    if (!o->hwnd) {
        delete o;
        if (auto_finished) auto_finished(user, false, {}, nullptr, {});
        else if (finished) finished(user, false, {});
        return;
    }
    g_overlay = o;
    ShowWindow(o->hwnd, SW_SHOW);
    SetWindowPos(o->hwnd, HWND_TOPMOST, o->screen_x, o->screen_y,
                 o->width, o->height, SWP_SHOWWINDOW);
    SetForegroundWindow(o->hwnd);
    SetFocus(o->hwnd);
    redraw(o, true);
}

void selector_open(void *user, RECT existing_screen_rect, RECT allowed_screen_rect, SelectorFinished finished,
                   const wchar_t *instruction, const wchar_t *ready, const wchar_t *cancel, const wchar_t *hint) {
    selector_open_internal(user, existing_screen_rect, allowed_screen_rect, finished, nullptr,
                           instruction, ready, cancel, hint);
}
void selector_open_auto(void *user, AutoSelectorFinished finished,
                        const wchar_t *instruction, const wchar_t *ready, const wchar_t *cancel, const wchar_t *hint) {
    RECT virtual_screen{GetSystemMetrics(SM_XVIRTUALSCREEN), GetSystemMetrics(SM_YVIRTUALSCREEN),
        GetSystemMetrics(SM_XVIRTUALSCREEN) + GetSystemMetrics(SM_CXVIRTUALSCREEN),
        GetSystemMetrics(SM_YVIRTUALSCREEN) + GetSystemMetrics(SM_CYVIRTUALSCREEN)};
    selector_open_internal(user, {}, virtual_screen, nullptr, finished,
                           instruction, ready, cancel, hint);
}
