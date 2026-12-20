// Region Capture - OBS Studio plugin
// Copyright (C) 2026 ninniku4410
// SPDX-License-Identifier: GPL-2.0-or-later
// OBS Region Capture v1.0.1: render fix and stable transparent dimensions.
// Render texrender output with the texture explicitly bound to OBS's base effect.
// Return stored crop dimensions even before the child capture is hooked.
// Never render the desktop as a fallback.
// The source creates a PRIVATE Window Capture tied to the selected window.
// No screen/monitor capture fallback is ever used. A local file may be selected as an optional standby image.
// No manual target dropdown is shown.
#include <obs-module.h>
#include <graphics/graphics.h>
#include <callback/proc.h>
#include <windows.h>
#include <dwmapi.h>
#include <initializer_list>
#include <cstdint>
#include <util/windows/window-helpers.h>
#include <util/dstr.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

#include "selector.h"
#include "properties-preview.h"
#include "properties-dialog.h"
#include "canvas-fit.h"
#include "window-identity.h"
#include "auto-capture-method.h"

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE("obs-region-capture", "en-US")

namespace {

struct Region {
    int x = 0, y = 0, w = 0, h = 0;
};

struct Source {
    obs_source_t *owner = nullptr;     // OBS owns this pointer
    std::mutex mutex;
    obs_source_t *target = nullptr;    // our referenced child source
    obs_source_t *standby = nullptr;   // optional private local image source
    std::string standby_path;
    std::string target_uuid;
    std::string auto_window;  // canonical OBS Window Capture value
    HWND anchored_hwnd = nullptr;
    DWORD anchored_pid = 0;
    std::string anchored_title;
    std::string anchored_class;
    std::string anchored_exe;
    Region region;
    bool include_cursor = true;
    // Set once by create(). Confirmation previews have their own capture and
    // never change scene transforms or the settings of a reused live source.
    bool preview_only = false;
    std::atomic<bool> selecting{false};
    std::atomic<bool> reviewing{false}; // uncommitted candidate in native Properties
    QPointer<QDialog> reviewing_dialog; // UI-thread only, cleared before candidate ref is released
    // The advertised source size and render mode change together. Scene-item
    // transforms are saved/restored on the UI thread, never in video_render.
    std::atomic<bool> standby_layout{true};
    std::atomic<bool> layout_pending{false};
    std::atomic<bool> layout_switching{false};
    std::atomic<bool> layout_initialized{false};
    std::atomic<bool> capture_fit_pending{false};
    long long selection_revision = 0; // protected by mutex
    std::atomic<uint64_t> canvas_size{0};
    // True while another window shares the selected window's exact
    // title/class/executable. OBS cannot be pinned to one HWND, so the hooked
    // window could be the other one. Starts true (fail closed) until checked.
    std::atomic<bool> ambiguous{true};
    // Last duplicate state shown in the properties window and OBS log.
    std::atomic<bool> reported_ambiguous{false};
    // True when the capture in use matches windows by title only (an existing
    // source with title priority); then other programs' windows count too.
    std::atomic<bool> title_only_match{false};
    float layout_elapsed = 0.0f; // video tick only
    gs_texrender_t *texrender = nullptr; // graphics-thread resource
};

struct TargetSnapshot {
    obs_source_t *source = nullptr; // acquired ref, caller releases
    obs_source_t *standby = nullptr; // acquired ref, caller releases
    bool has_configured_target = false;
    Region region;
    HWND anchored_hwnd = nullptr;
    DWORD anchored_pid = 0;
    std::string anchored_title;
    std::string anchored_class;
    std::string anchored_exe;
    bool auto_mode = false;
};

// Shared reference cleanup and UTF-8 conversion for selection callbacks.
void release_snapshot(TargetSnapshot &snap);
std::wstring utf8_to_wide(const std::string &str);

struct SelectionRequest {
    Source *owner;
    obs_source_t *owner_ref;
    HWND parent = nullptr;
    // Track the actual Qt dialog opened at the start of this request. HWNDs
    // can be recycled; the guarded pointer is cleared if the dialog dies.
    QPointer<QDialog> properties_dialog;
    bool from_standard_properties = false;
    bool apply_immediately = false;
    bool holds_selecting = true;
    bool staged_in_properties = false;
    // Contains only the candidate target/crop. It is NOT the owner's settings
    // object: obs_source_get_settings() returns a reference, not a copy.
    obs_data_t *pending = nullptr;
};

bool is_window(obs_source_t *src) {
    return src && std::strcmp(obs_source_get_unversioned_id(src), "window_capture") == 0;
}
bool is_game(obs_source_t *src) {
    return src && std::strcmp(obs_source_get_unversioned_id(src), "game_capture") == 0;
}
bool is_image(obs_source_t *src) {
    return src && std::strcmp(obs_source_get_unversioned_id(src), "image_source") == 0;
}
bool supported(obs_source_t *src) {
    return is_window(src) || is_game(src) || is_image(src);
}

const char *display_name(void *) { return obs_module_text("Source.Name"); }

// Locale strings use UTF-8. Windows MessageBoxW requires UTF-16.
std::wstring localized_wide(const char *key) {
    const char *utf8 = obs_module_text(key);
    if (!utf8) return L"";
    int length = MultiByteToWideChar(CP_UTF8, 0, utf8, -1, nullptr, 0);
    if (length <= 0) return L"";
    std::wstring wide(static_cast<size_t>(length), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8, -1, wide.data(), length);
    wide.pop_back(); // trim terminating NUL while keeping it accessible via c_str()
    return wide;
}



// OBS_SOURCE_COMPOSITE requires an audio_render callback even when this
// source deliberately produces video only. Return false: no audio produced.
// Audio can be captured separately using normal OBS audio sources.
bool silent_audio_render(void *, uint64_t *, struct obs_source_audio_mix *,
                         uint32_t, size_t, size_t) {
    return false;
}

TargetSnapshot snapshot(Source *s) {
    TargetSnapshot r;
    std::lock_guard<std::mutex> lock(s->mutex);
    r.region = s->region;
    r.has_configured_target = !s->target_uuid.empty() || !s->auto_window.empty();
    if (s->standby) r.standby = obs_source_get_ref(s->standby);
    r.auto_mode = s->anchored_hwnd != nullptr;
    r.anchored_hwnd = s->anchored_hwnd;
    r.anchored_pid = s->anchored_pid;
    r.anchored_title = s->anchored_title;
    r.anchored_class = s->anchored_class;
    r.anchored_exe = s->anchored_exe;
    if (s->target)
        r.source = obs_source_get_ref(s->target);
    return r;
}

// OBS Windows window_capture/game_capture exposes this process-local procedure.
// Treat all errors as unavailable: NEVER fall back to screen capture.
bool is_hooked(obs_source_t *src, std::string *title = nullptr,
               std::string *window_class = nullptr, std::string *executable = nullptr) {
    if (!src || obs_source_removed(src)) return false;
    if (is_image(src))
        return obs_source_get_width(src) > 0 && obs_source_get_height(src) > 0;
    if (!is_window(src) && !is_game(src)) return false;
    proc_handler_t *proc = obs_source_get_proc_handler(src);
    if (!proc) return false;
    calldata_t args = {};
    const bool success = proc_handler_call(proc, "get_hooked", &args);
    const bool active = success && calldata_bool(&args, "hooked");
    if (active) {
        if (title) {
            const char *val = calldata_string(&args, "title");
            *title = val ? val : "";
        }
        if (window_class) {
            const char *val = calldata_string(&args, "class");
            *window_class = val ? val : "";
        }
        if (executable) {
            const char *val = calldata_string(&args, "executable");
            *executable = val ? val : "";
        }
    }
    calldata_free(&args);
    return active;
}

// For games, forbid automatic foreground/fullscreen selection: it could switch
// to an unrelated game when the intended game exits.
bool safe_target_config(obs_source_t *src) {
    if (!src || obs_source_removed(src)) return false;
    if (is_image(src)) return true;
    obs_data_t *settings = obs_source_get_settings(src);
    if (!settings) return false;
    const char *window = obs_data_get_string(settings, "window");
    bool safe = window && *window;
    if (is_game(src)) {
        const char *mode = obs_data_get_string(settings, "capture_mode");
        safe = safe && mode && std::strcmp(mode, "window") == 0;
    }
    // OBS 32 window priorities: 0 = class, 1 = title only, 2 = executable.
    // Class matching (0) can fall back to unrelated windows of the same type,
    // so it is rejected. 1 and 2 never show a wrong window here: the hooked
    // window is always re-checked against the selected title/class/exe, and
    // a closed target switches to the standby image, never to a capture.
    const long long priority = obs_data_get_int(settings, "priority");
    safe = safe && (priority == 1 || priority == 2);
    obs_data_release(settings);
    return safe;
}

bool ready(obs_source_t *src) {
    return src && supported(src) && safe_target_config(src) && is_hooked(src);
}

// Validate the original HWND as well as the OBS capture source. A closed
// window MUST NOT expose an old frame or desktop content; an explicitly
// configured standby image may be rendered instead. Exact title matching
// is intentionally strict (privacy first).
bool ready_snapshot(const TargetSnapshot &snap) {
    if (!ready(snap.source)) return false;
    if (!snap.auto_mode) return true;
    HWND hwnd = snap.anchored_hwnd;
    if (!hwnd || !IsWindow(hwnd) || IsIconic(hwnd) || !IsWindowVisible(hwnd)) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid || pid != snap.anchored_pid) return false;
    struct dstr title = {}, cls = {};
    ms_get_window_title(&title, hwnd);
    ms_get_window_class(&cls, hwnd);
    const bool identical = title.array && cls.array &&
        region_capture::same_window_identity(snap.anchored_title, snap.anchored_class,
                                             title.array, cls.array);
    dstr_free(&title); dstr_free(&cls);
    if (!identical) return false;
    std::string hooked_title, hooked_class, hooked_exe;
    if (!is_hooked(snap.source, &hooked_title, &hooked_class, &hooked_exe)) return false;
    return hooked_title == snap.anchored_title && hooked_class == snap.anchored_class &&
           hooked_exe == snap.anchored_exe;
}

// OBS Window/Game Capture finds its window by title/executable, never by
// HWND, and get_hooked reports no HWND either. Count the windows OBS itself
// could pick for the selected target, using OBS's own rule (window_rating in
// libobs window-helpers.c): candidates are visible, non-tool, non-child
// windows (minimized and cloaked included) whose executable can be read; the
// title is compared case-insensitively; with executable priority (2) the
// executable must also match, with title priority (1) it is ignored. The
// class is never part of OBS's choice. If more than one window qualifies,
// OBS may hook either of them, so the selection is treated as ambiguous.
struct IdentityCount {
    std::string title, exe;
    bool title_only = false;
    DWORD own_pid = 0;
    int count = 0;
};
BOOL CALLBACK count_identity_window(HWND hwnd, LPARAM raw) {
    auto *c = reinterpret_cast<IdentityCount *>(raw);
    if (!IsWindowVisible(hwnd)) return TRUE;
    if ((GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) ||
        (GetWindowLongPtrW(hwnd, GWL_STYLE) & WS_CHILD))
        return TRUE;
    // OBS's own windows are never a target. Skipping them also avoids
    // GetWindowText sending WM_GETTEXT to the busy OBS UI thread.
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid || pid == c->own_pid) return TRUE;
    struct dstr title = {}, exe = {};
    bool match = false;
    if (ms_get_window_exe(&exe, hwnd) && exe.array) { // OBS skips unreadable ones
        ms_get_window_title(&title, hwnd);
        match = title.array && astrcmpi(title.array, c->title.c_str()) == 0 &&
                (c->title_only || astrcmpi(exe.array, c->exe.c_str()) == 0);
    }
    dstr_free(&title);
    dstr_free(&exe);
    if (match && ++c->count > 1) return FALSE; // two are enough to decide
    return TRUE;
}
int count_identity_windows(const std::string &title, const std::string &exe, bool title_only) {
    if (title.empty()) return 0;
    IdentityCount c{title, exe, title_only, GetCurrentProcessId(), 0};
    EnumWindows(count_identity_window, reinterpret_cast<LPARAM>(&c));
    return c.count;
}

// Asks an open properties window to rebuild so the duplicate-window warning
// appears or disappears. Runs on the UI thread; holds a source reference.
void refresh_properties_ui(void *opaque) {
    auto *ref = static_cast<obs_source_t *>(opaque);
    if (!obs_source_removed(ref)) obs_source_update_properties(ref);
    obs_source_release(ref);
}

void report_ambiguity(Source *s, bool ambiguous) {
    if (s->reported_ambiguous.exchange(ambiguous) == ambiguous) return;
    if (s->preview_only) return;
    // The window title is deliberately not logged: logs are often shared.
    blog(ambiguous ? LOG_WARNING : LOG_INFO,
         ambiguous ? "obs-region-capture: another window with the same title is open; output hidden until only one remains"
                   : "obs-region-capture: duplicate window closed; output resumed");
    if (auto *ref = obs_source_get_ref(s->owner))
        obs_queue_task(OBS_TASK_UI, refresh_properties_ui, ref, false);
}

// Called every video tick so a duplicate is noticed before the next frame.
void update_ambiguity(Source *s) {
    std::string title, exe;
    {
        std::lock_guard<std::mutex> lock(s->mutex);
        if (!s->anchored_hwnd) {
            s->ambiguous.store(false);
            report_ambiguity(s, false);
            return;
        }
        title = s->anchored_title;
        exe = s->anchored_exe;
    }
    const bool ambiguous = count_identity_windows(title, exe, s->title_only_match.load()) > 1;
    s->ambiguous.store(ambiguous);
    report_ambiguity(s, ambiguous);
}

Region bounded(const Region &r, uint32_t sw, uint32_t sh) {
    Region out;
    if (!sw || !sh) return out;
    out.x = std::clamp(r.x, 0, static_cast<int>(sw) - 1);
    out.y = std::clamp(r.y, 0, static_cast<int>(sh) - 1);
    out.w = r.w > 0 ? std::min(r.w, static_cast<int>(sw) - out.x) : static_cast<int>(sw) - out.x;
    out.h = r.h > 0 ? std::min(r.h, static_cast<int>(sh) - out.y) : static_cast<int>(sh) - out.y;
    return out;
}

void update_cursor(obs_source_t *target, bool enable) {
    if (!target || (!is_window(target) && !is_game(target))) return;
    const char *key = is_window(target) ? "cursor" : "capture_cursor";
    obs_data_t *settings = obs_source_get_settings(target);
    if (!settings) return;
    bool changed = false;
    if (obs_data_get_bool(settings, key) != enable) {
        obs_data_set_bool(settings, key, enable);
        changed = true;
    }
    // Never allow class matching (see safe_target_config).
    const long long priority = obs_data_get_int(settings, "priority");
    if (priority != 1 && priority != 2) {
        obs_data_set_int(settings, "priority", 2);
        changed = true;
    }
    if (changed) obs_source_update(target, settings);
    obs_data_release(settings);
}

// Capture method of Region Capture's own private Window Capture.
// OBS's Automatic chooses from known window classes; it does not detect
// failed/black output. Prefer WGC on supported hosts instead of relying on
// that class list. On hosts without WGC, retain OBS Automatic (BitBlt).
// A legitimately black video frame cannot safely indicate capture failure.
constexpr long long kMethodAuto = 0, kMethodWgc = 2;
long long capture_method(obs_data_t *settings) {
    const long long m = obs_data_get_int(settings, "capture_method");
    return (m < kMethodAuto || m > kMethodWgc) ? kMethodAuto : m;
}

// Ask OBS's own Window Capture properties whether WGC is available. The
// "method" list disables WGC when OBS's WGC backend is unsupported. This
// avoids guessing from the OS build number or a video's pixel content.
bool private_wgc_available(obs_source_t *target) {
    if (!target || !is_window(target)) return false;
    obs_properties_t *props = obs_source_properties(target);
    if (!props) return false;
    bool available = false;
    obs_property_t *methods = obs_properties_get(props, "method");
    if (methods && obs_property_get_type(methods) == OBS_PROPERTY_LIST) {
        for (size_t i = 0; i < obs_property_list_item_count(methods); ++i) {
            if (obs_property_list_item_int(methods, i) == kMethodWgc &&
                !obs_property_list_item_disabled(methods, i)) {
                available = true;
                break;
            }
        }
    }
    obs_properties_destroy(props);
    return available;
}

// Only touch Region Capture's own private source. Reused Window/Game Capture
// sources keep their settings, as before.
void update_method(obs_source_t *target, long long requested) {
    if (!target || !is_window(target)) return;
    const long long effective = region_capture::private_capture_method(
        requested, requested == kMethodAuto && private_wgc_available(target));
    obs_data_t *settings = obs_source_get_settings(target);
    if (!settings) return;
    if (obs_data_get_int(settings, "method") != effective) {
        obs_data_set_int(settings, "method", effective);
        obs_source_update(target, settings);
        blog(LOG_INFO, "obs-region-capture: capture method %s",
             effective == kMethodWgc ? "WGC" :
             effective == 1 ? "BitBlt" : "OBS Automatic (WGC unavailable)");
    }
    obs_data_release(settings);
}

void update(void *data, obs_data_t *settings) {
    auto *s = static_cast<Source *>(data);
    if (!s || !settings) return;
    const char *uuid_value = obs_data_get_string(settings, "target_uuid");
    const char *auto_value = obs_data_get_string(settings, "auto_window");
    const std::string uuid = uuid_value ? uuid_value : "";
    const std::string auto_window = auto_value ? auto_value : "";
    const char *standby_value = obs_data_get_string(settings, "standby_file");
    const std::string standby_path = standby_value ? standby_value : "";
    Region next = {
        static_cast<int>(obs_data_get_int(settings, "region_x")),
        static_cast<int>(obs_data_get_int(settings, "region_y")),
        static_cast<int>(obs_data_get_int(settings, "region_w")),
        static_cast<int>(obs_data_get_int(settings, "region_h"))
    };
    next.x = std::max(0, next.x); next.y = std::max(0, next.y);
    next.w = std::clamp(next.w, 0, 16384); next.h = std::clamp(next.h, 0, 16384);
    const bool cursor = obs_data_get_bool(settings, "include_cursor");
    const long long method = capture_method(settings);
    const auto raw_hwnd = static_cast<uintptr_t>(obs_data_get_int(settings, "auto_hwnd"));
    const HWND anchor = reinterpret_cast<HWND>(raw_hwnd);
    const DWORD pid = static_cast<DWORD>(obs_data_get_int(settings, "auto_pid"));
    auto string_setting = [&](const char *key) -> std::string {
        const char *value = obs_data_get_string(settings, key);
        return value ? value : "";
    };
    const std::string title = string_setting("auto_title");
    const std::string cls = string_setting("auto_class");
    const std::string exe = string_setting("auto_exe");

    bool unchanged = false;
    bool standby_unchanged = false;
    {
        std::lock_guard<std::mutex> lock(s->mutex);
        unchanged = (s->target && s->auto_window == auto_window && s->target_uuid == uuid);
        // Changing the fit mode must not recreate the image source or cause a flicker.
        standby_unchanged = (s->standby_path == standby_path);
        // A newly selected target stays hidden until the next tick has
        // checked it for same-named windows.
        if (s->anchored_hwnd != anchor || s->anchored_title != title ||
            s->anchored_class != cls || s->anchored_exe != exe)
            s->ambiguous.store(true);
        s->standby_path = standby_path;
        s->target_uuid = uuid;
        s->auto_window = auto_window;
        s->anchored_hwnd = anchor;
        s->anchored_pid = pid;
        s->anchored_title = title;
        s->anchored_class = cls;
        s->anchored_exe = exe;
        s->region = next;
        s->include_cursor = cursor;
        const long long revision = obs_data_get_int(settings, "selection_revision");
        if (s->selection_revision != revision) {
            s->selection_revision = revision;
            s->capture_fit_pending.store(true);
        }
    }
    if (!standby_unchanged) {
        obs_source_t *replacement = nullptr;
        obs_source_t *existing_target = nullptr;
        {
            std::lock_guard<std::mutex> lock(s->mutex);
            existing_target = s->target;
        }
        if (!standby_path.empty()) {
            obs_data_t *standby_settings = obs_data_create();
            obs_data_set_string(standby_settings, "file", standby_path.c_str());
            obs_data_set_bool(standby_settings, "unload", false);
            replacement = obs_source_create_private("image_source", "RegionCapture standby", standby_settings);
            obs_data_release(standby_settings);
            if (replacement && replacement != existing_target &&
                !obs_source_add_active_child(s->owner, replacement)) {
                obs_source_release(replacement);
                replacement = nullptr;
            }
        }
        obs_source_t *old = nullptr;
        {
            std::lock_guard<std::mutex> lock(s->mutex);
            old = s->standby;
            s->standby = replacement;
        }
        if (old) {
            if (old != existing_target && old != replacement)
                obs_source_remove_active_child(s->owner, old);
            obs_source_release(old);
        }
    }
    if (unchanged) {
        auto snap = snapshot(s);
        if (snap.source) {
            if (!s->preview_only || !auto_window.empty())
                update_cursor(snap.source, cursor);
            if (!auto_window.empty()) update_method(snap.source, method);
            obs_source_release(snap.source);
        }
        if (snap.standby) obs_source_release(snap.standby);
        return;
    }
    obs_source_t *new_target = nullptr;
    if (!auto_window.empty()) {
        // Private source: user never has to manage a second source in OBS.
        obs_data_t *cfg = obs_data_create();
        obs_data_set_string(cfg, "window", auto_window.c_str());
        // Executable priority: OBS only considers windows of the selected
        // program and prefers the exact title. With title priority (1) OBS
        // ignores the executable, so a launcher or another program with the
        // same title could be hooked instead of the selected window.
        obs_data_set_int(cfg, "priority", 2);
        obs_data_set_bool(cfg, "cursor", cursor);
        obs_data_set_bool(cfg, "client_area", true);
        obs_data_set_bool(cfg, "capture_audio", false);
        obs_data_set_int(cfg, "method", method);
        new_target = obs_source_create_private("window_capture", "RegionCapture private target", cfg);
        obs_data_release(cfg);
        // Resolve Automatic before the new source is attached and rendered.
        // WGC is preferred on supported hosts, regardless of window class.
        if (new_target) update_method(new_target, method);
    } else if (!uuid.empty()) {
        new_target = obs_get_source_by_uuid(uuid.c_str());
        if (new_target && (!supported(new_target) || new_target == s->owner ||
                           obs_source_removed(new_target))) {
            obs_source_release(new_target);
            new_target = nullptr;
        }
    }
    obs_source_t *existing_standby = nullptr;
    {
        std::lock_guard<std::mutex> lock(s->mutex);
        existing_standby = s->standby;
    }
    if (new_target && new_target != existing_standby &&
        !obs_source_add_active_child(s->owner, new_target)) {
        obs_source_release(new_target);
        new_target = nullptr;
    }
    obs_source_t *old_target = nullptr;
    {
        std::lock_guard<std::mutex> lock(s->mutex);
        old_target = s->target;
        s->target = new_target;
    }
    if (old_target) {
        if (old_target != existing_standby && old_target != new_target)
            obs_source_remove_active_child(s->owner, old_target);
        obs_source_release(old_target);
    }
    if (new_target) {
        if (!s->preview_only || !auto_window.empty())
            update_cursor(new_target, cursor);
        obs_data_t *target_settings = obs_source_get_settings(new_target);
        s->title_only_match.store(target_settings && obs_data_get_int(target_settings, "priority") == 1);
        obs_data_release(target_settings);
    }
}

void defaults(obs_data_t *settings) {
    obs_data_set_default_string(settings, "target_uuid", "");
    obs_data_set_default_string(settings, "auto_window", "");
    obs_data_set_default_int(settings, "auto_hwnd", 0);
    obs_data_set_default_int(settings, "auto_pid", 0);
    obs_data_set_default_int(settings, "selection_revision", 0);
    obs_data_set_default_int(settings, "region_x", 0);
    obs_data_set_default_int(settings, "region_y", 0);
    obs_data_set_default_int(settings, "region_w", 0); // 0 = entire remaining width
    obs_data_set_default_int(settings, "region_h", 0);
    obs_data_set_default_bool(settings, "include_cursor", true);
    obs_data_set_default_bool(settings, "apply_selection_immediately", false);
    obs_data_set_default_int(settings, "capture_method", kMethodAuto);
    obs_data_set_default_string(settings, "standby_file", "");
}

std::wstring utf8_to_wide(const std::string &str) {
    if (str.empty()) return {};
    int size = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, str.c_str(), -1, nullptr, 0);
    if (size <= 1) return {};
    std::wstring result(static_cast<size_t>(size), L'\0');
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, str.c_str(), -1, result.data(), size);
    result.resize(result.size() - 1);
    return result;
}

struct FindWindowArgs {
    std::wstring title, cls;
    HWND result = nullptr;
};
BOOL CALLBACK find_target_window(HWND hwnd, LPARAM raw) {
    auto *args = reinterpret_cast<FindWindowArgs *>(raw);
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) return TRUE;
    wchar_t buf[2048]{};
    GetWindowTextW(hwnd, buf, 2048);
    if (args->title != buf) return TRUE;
    if (!args->cls.empty()) {
        wchar_t cls[512]{};
        GetClassNameW(hwnd, cls, 512);
        if (args->cls != cls) return TRUE;
    }
    args->result = hwnd;
    return FALSE;
}

bool window_client_rect(obs_source_t *src, RECT *out) {
    if (!src || (!is_window(src) && !is_game(src))) return false;
    std::string title, cls;
    if (!is_hooked(src, &title, &cls) || title.empty()) return false;
    FindWindowArgs match{utf8_to_wide(title), utf8_to_wide(cls), nullptr};
    if (match.title.empty()) return false;
    EnumWindows(find_target_window, reinterpret_cast<LPARAM>(&match));
    if (!match.result) return false;
    RECT r{};
    if (!GetClientRect(match.result, &r)) return false;
    POINT top_left{r.left, r.top}, bottom_right{r.right, r.bottom};
    if (!ClientToScreen(match.result, &top_left) || !ClientToScreen(match.result, &bottom_right)) return false;
    *out = {top_left.x, top_left.y, bottom_right.x, bottom_right.y};
    return out->right - out->left >= 32 && out->bottom - out->top >= 32;
}

// Existing Game Capture sources are preferred when they already hook exactly
// this window. Never reuse broad any-fullscreen sources (privacy rule).
struct ExistingCaptureMatch {
    std::string title, cls, exe, uuid;
};
bool find_matching_existing(void *opaque, obs_source_t *src) {
    auto *data = static_cast<ExistingCaptureMatch *>(opaque);
    if (!supported(src) || is_image(src) || !safe_target_config(src)) return true;
    std::string title, cls, exe;
    if (!is_hooked(src, &title, &cls, &exe)) return true;
    if (title != data->title || cls != data->cls || exe != data->exe) return true;
    const char *uuid = obs_source_get_uuid(src);
    if (!uuid) return true;
    // Prefer existing Game Capture over Window Capture, if available.
    if (data->uuid.empty() || is_game(src)) data->uuid = uuid;
    return !is_game(src);
}

// Encode a target window in OBS's own canonical title:class:exe syntax.
// Both ':' and '#' are escaped exactly as OBS's ms_fill_window_list does.
std::string encode_field(const char *input) {
    std::string out;
    for (const char *p = input; p && *p; ++p) {
        if (*p == '#') out += "#22";
        else if (*p == ':') out += "#3A";
        else out += *p;
    }
    return out;
}

// A missing hook is NOT proof that the selected window closed.
// Keep temporary hook interruptions transparent; minimization and verified
// identity changes are separate explicit standby conditions.
bool target_closed(const TargetSnapshot &snap) {
    if (snap.anchored_hwnd) {
        if (!IsWindow(snap.anchored_hwnd)) return true;
        DWORD pid = 0;
        GetWindowThreadProcessId(snap.anchored_hwnd, &pid);
        return pid != 0 && pid != snap.anchored_pid;
    }
    // Legacy configurations without a verified HWND: only a removed source
    // proves loss. Never infer closure just because the hook is unavailable.
    return snap.source && obs_source_removed(snap.source);
}

// The selected window itself is minimized to the taskbar. This is an explicit
// user action, so the standby image is shown (transparent if none is set)
// until the window is restored. Only the verified original window counts.
bool target_minimized(const TargetSnapshot &snap) {
    if (!snap.anchored_hwnd || !IsWindow(snap.anchored_hwnd)) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(snap.anchored_hwnd, &pid);
    return pid != 0 && pid == snap.anchored_pid && IsIconic(snap.anchored_hwnd);
}

// Browser tab detachment (or switching to another tab) often changes the
// title of the ORIGINAL window while its HWND and PID stay valid. The old
// capture can no longer be trusted, but leaving the scene transparent looks
// black when the OBS canvas is black. Show the user's configured standby
// image instead. Do NOT follow a new HWND based on a matching title alone:
// that could capture a different tab or window without user approval.
// Failure to read window identity is NOT proof of a change; keep that case
// transparent rather than guessing which window should be shown.
bool target_identity_changed(const TargetSnapshot &snap) {
    if (!snap.auto_mode || !snap.anchored_hwnd || !IsWindow(snap.anchored_hwnd))
        return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(snap.anchored_hwnd, &pid);
    if (!pid || pid != snap.anchored_pid) return false;
    struct dstr title = {}, cls = {};
    ms_get_window_title(&title, snap.anchored_hwnd);
    ms_get_window_class(&cls, snap.anchored_hwnd);
    const bool changed = title.array && cls.array &&
        !region_capture::same_window_identity(snap.anchored_title, snap.anchored_class,
                                              title.array, cls.array);
    dstr_free(&title);
    dstr_free(&cls);
    return changed;
}

bool wants_standby(const TargetSnapshot &snap) {
    return region_capture::use_standby(snap.has_configured_target,
                                       target_closed(snap) || target_minimized(snap) ||
                                       target_identity_changed(snap));
}

void refresh_canvas(Source *s) {
    struct obs_video_info video = {};
    if (obs_get_video_info(&video) && video.base_width && video.base_height)
        s->canvas_size.store((static_cast<uint64_t>(video.base_width) << 32) | video.base_height);
}

region_capture::Size fit_size(Source *s, uint32_t w, uint32_t h) {
    const auto packed = s->canvas_size.load();
    return region_capture::canvas_fit_size(w, h, static_cast<uint32_t>(packed >> 32),
                                          static_cast<uint32_t>(packed));
}

// Save each scene item's transform independently. These private settings are
// serialized by OBS along with the scene collection, not in a global file.
constexpr const char *layout_active = "region_capture.layout.active";
constexpr const char *layout_image = "region_capture.layout.image";
constexpr const char *layout_capture = "region_capture.layout.capture";
constexpr const char *old_auto_fit = "region_capture.last_auto_fit_scale";

void save_layout(obs_sceneitem_t *item, obs_data_t *priv, bool image) {
    struct obs_transform_info t = {};
    struct obs_sceneitem_crop c = {};
    obs_sceneitem_get_info2(item, &t);
    obs_sceneitem_get_crop(item, &c);
    obs_data_t *d = obs_data_create();
    obs_data_set_vec2(d, "pos", &t.pos);
    obs_data_set_vec2(d, "scale", &t.scale);
    obs_data_set_vec2(d, "bounds", &t.bounds);
    obs_data_set_double(d, "rot", t.rot);
    obs_data_set_int(d, "align", t.alignment);
    obs_data_set_int(d, "bounds_type", t.bounds_type);
    obs_data_set_int(d, "bounds_align", t.bounds_alignment);
    obs_data_set_bool(d, "crop_to_bounds", t.crop_to_bounds);
    obs_data_set_int(d, "left", c.left);
    obs_data_set_int(d, "right", c.right);
    obs_data_set_int(d, "top", c.top);
    obs_data_set_int(d, "bottom", c.bottom);
    obs_data_set_obj(priv, image ? layout_image : layout_capture, d);
    obs_data_release(d);
}

void restore_layout(obs_sceneitem_t *item, obs_data_t *priv, bool image) {
    struct obs_transform_info t = {};
    struct obs_sceneitem_crop c = {};
    obs_data_t *d = obs_data_get_obj(priv, image ? layout_image : layout_capture);
    if (d) {
        obs_data_get_vec2(d, "pos", &t.pos);
        obs_data_get_vec2(d, "scale", &t.scale);
        obs_data_get_vec2(d, "bounds", &t.bounds);
        t.rot = static_cast<float>(obs_data_get_double(d, "rot"));
        t.alignment = static_cast<uint32_t>(obs_data_get_int(d, "align"));
        t.bounds_type = static_cast<obs_bounds_type>(obs_data_get_int(d, "bounds_type"));
        t.bounds_alignment = static_cast<uint32_t>(obs_data_get_int(d, "bounds_align"));
        t.crop_to_bounds = obs_data_get_bool(d, "crop_to_bounds");
        c.left = static_cast<int>(obs_data_get_int(d, "left"));
        c.right = static_cast<int>(obs_data_get_int(d, "right"));
        c.top = static_cast<int>(obs_data_get_int(d, "top"));
        c.bottom = static_cast<int>(obs_data_get_int(d, "bottom"));
        obs_data_release(d);
    } else {
        // First use of this layout: native fitted source size, top-left.
        // Keep a deliberate bounds box (e.g. an existing decorative frame).
        obs_sceneitem_get_info2(item, &t);
        if (t.bounds_type == OBS_BOUNDS_NONE) {
            t = {};
            t.scale.x = t.scale.y = 1.0f;
            t.alignment = OBS_ALIGN_LEFT | OBS_ALIGN_TOP;
        }
    }
    obs_sceneitem_defer_update_begin(item);
    obs_sceneitem_set_info2(item, &t);
    obs_sceneitem_set_crop(item, &c);
    obs_sceneitem_defer_update_end(item);
}

struct LayoutItems {
    obs_source_t *owner;
    std::vector<obs_sceneitem_t *> items;
};

bool collect_item(obs_scene_t *, obs_sceneitem_t *item, void *opaque) {
    auto &list = *static_cast<LayoutItems *>(opaque);
    if (obs_sceneitem_is_group(item))
        obs_sceneitem_group_enum_items(item, collect_item, opaque);
    if (obs_sceneitem_get_source(item) == list.owner &&
        std::find(list.items.begin(), list.items.end(), item) == list.items.end()) {
        obs_sceneitem_addref(item);
        list.items.push_back(item);
    }
    return true;
}
bool collect_scene(void *opaque, obs_source_t *scene_source) {
    if (auto *scene = obs_scene_from_source(scene_source))
        obs_scene_enum_items(scene, collect_item, opaque);
    return true;
}

void constrain_confirmed_item(obs_sceneitem_t *item, region_capture::Size size,
                              uint32_t cw, uint32_t ch) {
    // A frame, rotation or group may deliberately define a different layout.
    // Source-level fit still applies to all of them; only plain unlocked
    // scene items get the additional explicit-selection transform guard.
    auto *scene = obs_sceneitem_get_scene(item);
    if (!scene || obs_scene_is_group(scene) || obs_sceneitem_locked(item)) return;
    struct obs_transform_info t = {};
    struct obs_sceneitem_crop crop = {};
    obs_sceneitem_get_info2(item, &t);
    obs_sceneitem_get_crop(item, &crop);
    if (t.bounds_type != OBS_BOUNDS_NONE || t.rot != 0.0f ||
        !std::isfinite(t.scale.x) || !std::isfinite(t.scale.y) ||
        !std::isfinite(t.pos.x) || !std::isfinite(t.pos.y) ||
        t.scale.x <= 0 || t.scale.y <= 0) return;
    const double w = static_cast<double>(size.w) - crop.left - crop.right;
    const double h = static_cast<double>(size.h) - crop.top - crop.bottom;
    if (w <= 0 || h <= 0) return;
    const auto shrink = region_capture::limit_scale(w * t.scale.x, h * t.scale.y, cw, ch);
    t.scale.x = static_cast<float>(t.scale.x * shrink);
    t.scale.y = static_cast<float>(t.scale.y * shrink);
    const double ax = (t.alignment & OBS_ALIGN_LEFT) ? 0.0 : (t.alignment & OBS_ALIGN_RIGHT) ? 1.0 : 0.5;
    const double ay = (t.alignment & OBS_ALIGN_TOP) ? 0.0 : (t.alignment & OBS_ALIGN_BOTTOM) ? 1.0 : 0.5;
    const auto x = region_capture::fit_axis(w, t.scale.x, t.pos.x, ax, cw);
    const auto y = region_capture::fit_axis(h, t.scale.y, t.pos.y, ay, ch);
    t.pos.x = static_cast<float>(x.pos);
    t.pos.y = static_cast<float>(y.pos);
    obs_sceneitem_set_info2(item, &t);
}

struct LayoutRequest { Source *s; obs_source_t *owner_ref; };
void sync_layout_ui(void *opaque) {
    auto *req = static_cast<LayoutRequest *>(opaque);
    auto *s = req->s;
    if (!obs_source_removed(req->owner_ref)) {
        auto snap = snapshot(s);
        const bool next = wants_standby(snap);
        const uint32_t raw_w = static_cast<uint32_t>(std::max(0, snap.region.w));
        const uint32_t raw_h = static_cast<uint32_t>(std::max(0, snap.region.h));
        const auto packed = s->canvas_size.load();
        const uint32_t cw = static_cast<uint32_t>(packed >> 32), ch = static_cast<uint32_t>(packed);
        const bool confirmed = !next && s->capture_fit_pending.exchange(false);
        const bool constrain = confirmed && cw && ch && raw_w && raw_h && (raw_w > cw || raw_h > ch);
        release_snapshot(snap);
        const bool previous = s->standby_layout.load();
        LayoutItems list{req->owner_ref, {}};
        obs_enum_scenes(collect_scene, &list);
        // OBS 32 canvas enumeration can contain additional scene items.
        if (auto *canvas = obs_get_main_canvas()) {
            obs_canvas_enum_scenes(canvas, collect_scene, &list);
            obs_canvas_release(canvas);
        }
        if (previous != next || constrain) s->layout_switching.store(true);
        std::vector<obs_sceneitem_t *> restore;
        for (auto *item : list.items) {
            obs_data_t *priv = obs_sceneitem_get_private_settings(item);
            if (!priv) continue;
            const bool known = obs_data_has_user_value(priv, layout_active);
            const bool prior = known ? obs_data_get_bool(priv, layout_active) : previous;
            // Undo a beta.2 automatic scale only if it was really applied and
            // is still unchanged. The new source-level fit replaces it.
            const double old = obs_data_get_double(priv, old_auto_fit);
            if (old > 0.0 && old < 1.0) {
                struct vec2 v = {};
                obs_sceneitem_get_scale(item, &v);
                if (obs_sceneitem_get_bounds_type(item) == OBS_BOUNDS_NONE &&
                    std::abs(v.x - old) < 1e-6 && std::abs(v.y - old) < 1e-6) {
                    v.x = v.y = 1.0f;
                    obs_sceneitem_set_scale(item, &v);
                }
                obs_data_unset_user_value(priv, old_auto_fit);
            }
            if (prior != next) {
                s->layout_switching.store(true);
                save_layout(item, priv, prior);
                restore.push_back(item);
            }
            if (!known || prior != next) obs_data_set_bool(priv, layout_active, next);
            obs_data_release(priv);
        }
        s->standby_layout.store(next);
        for (auto *item : restore) {
            obs_data_t *priv = obs_sceneitem_get_private_settings(item);
            if (priv) {
                restore_layout(item, priv, next);
                obs_data_release(priv);
            }
        }
        if (constrain) {
            const auto size = fit_size(s, raw_w, raw_h);
            for (auto *item : list.items) constrain_confirmed_item(item, size, cw, ch);
        }
        for (auto *item : list.items) obs_sceneitem_release(item);
        s->layout_switching.store(false);
        s->layout_initialized.store(true);
    }
    s->layout_pending.store(false);
    obs_source_release(req->owner_ref);
    delete req;
}

void request_layout_sync(Source *s) {
    if (s->preview_only) {
        // This private source has no scene items. Its preview display fits
        // the image itself; enumerating/modifying live scenes is unnecessary.
        auto snap = snapshot(s);
        s->standby_layout.store(wants_standby(snap));
        release_snapshot(snap);
        s->layout_initialized.store(true);
        s->capture_fit_pending.store(false);
        return;
    }
    if (s->layout_pending.exchange(true)) return;
    auto *ref = obs_source_get_ref(s->owner);
    if (!ref) { s->layout_pending.store(false); return; }
    obs_queue_task(OBS_TASK_UI, sync_layout_ui, new LayoutRequest{s, ref}, false);
}

// Release one selection transaction on the UI thread. A strong source ref
// keeps Source alive even if its scene item is removed while a dialog is open.
void finish_selection(SelectionRequest *req) {
    if (req->holds_selecting) req->owner->selecting.store(false);
    if (req->staged_in_properties) {
        req->owner->reviewing_dialog.clear();
        req->owner->reviewing.store(false);
    }
    obs_data_release(req->pending);
    obs_source_release(req->owner_ref);
    delete req;
}

void selection_error(SelectionRequest *req, const char *key) {
    const auto message = localized_wide(key);
    const auto title = localized_wide("Dialog.Title");
    const HWND parent = req->parent && IsWindow(req->parent) ? req->parent : nullptr;
    MessageBoxW(parent, message.c_str(), title.c_str(), MB_OK | MB_ICONINFORMATION);
}

bool selection_origin_open(const SelectionRequest *req) {
    return IsWindow(req->parent) &&
        (!req->from_standard_properties ||
         (req->properties_dialog && req->properties_dialog->isVisible()));
}

// A preview can stay open while the chosen window closes, changes identity,
// or gains a same-named sibling. Validate again at OK, not just at drag time.
bool pending_window_available(SelectionRequest *req, bool *duplicate) {
    *duplicate = false;
    if (!req->pending || obs_source_removed(req->owner_ref)) return false;
    const HWND hwnd = reinterpret_cast<HWND>(static_cast<uintptr_t>(
        obs_data_get_int(req->pending, "auto_hwnd")));
    if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd)) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid || pid != static_cast<DWORD>(obs_data_get_int(req->pending, "auto_pid"))) return false;
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked)
        return false;
    struct dstr title = {}, cls = {}, exe = {};
    ms_get_window_title(&title, hwnd);
    ms_get_window_class(&cls, hwnd);
    ms_get_window_exe(&exe, hwnd);
    const bool same = title.array && cls.array && exe.array &&
        std::strcmp(title.array, obs_data_get_string(req->pending, "auto_title")) == 0 &&
        std::strcmp(cls.array, obs_data_get_string(req->pending, "auto_class")) == 0 &&
        astrcmpi(exe.array, obs_data_get_string(req->pending, "auto_exe")) == 0;
    if (same) *duplicate = count_identity_windows(title.array, exe.array, false) > 1;
    dstr_free(&title); dstr_free(&cls); dstr_free(&exe);
    return same && !*duplicate;
}

bool commit_selection(SelectionRequest *req) {
    if (obs_source_removed(req->owner_ref) || !selection_origin_open(req)) return false;
    bool duplicate = false;
    if (!pending_window_available(req, &duplicate)) {
        selection_error(req, duplicate ? "Error.DuplicateWindow" : "Error.WindowUnavailable");
        return false;
    }
    // Apply only target/crop fields. In particular, never copy transient
    // preview flags or overwrite unrelated options with an earlier snapshot.
    obs_data_t *current = obs_source_get_settings(req->owner_ref);
    const long long revision = obs_data_get_int(current, "selection_revision");
    obs_data_release(current);
    obs_data_set_int(req->pending, "selection_revision",
                     revision < 0 || revision >= 2147483647 ? 1 : revision + 1);
    obs_source_update(req->owner_ref, req->pending);
    request_layout_sync(req->owner);
    // Do not log window titles: logs can be shared with other people.
    blog(LOG_INFO, "obs-region-capture: selected range applied");
    return true;
}

// The pending capture's source is private and has no scene items. Its
// non-crop options follow the still-usable native Properties controls;
// the candidate target and crop never enter the live settings before OK.
void refresh_properties_candidate(void *opaque, obs_source_t *preview) {
    auto *req = static_cast<SelectionRequest *>(opaque);
    if (!preview || obs_source_removed(req->owner_ref)) return;
    obs_data_t *current = obs_source_get_settings(req->owner_ref);
    obs_data_t *previous = obs_source_get_settings(preview);
    obs_data_t *changes = obs_data_create();
    bool changed = false;
    const bool cursor = obs_data_get_bool(current, "include_cursor");
    if (cursor != obs_data_get_bool(previous, "include_cursor")) {
        obs_data_set_bool(changes, "include_cursor", cursor);
        changed = true;
    }
    const long long method = capture_method(current);
    if (method != capture_method(previous)) {
        obs_data_set_int(changes, "capture_method", method);
        changed = true;
    }
    const char *standby = obs_data_get_string(current, "standby_file");
    if (std::strcmp(standby, obs_data_get_string(previous, "standby_file")) != 0) {
        obs_data_set_string(changes, "standby_file", standby);
        changed = true;
    }
    if (changed) obs_source_update(preview, changes);
    obs_data_release(changes);
    obs_data_release(previous);
    obs_data_release(current);
}

bool confirm_properties_candidate(void *opaque) {
    return commit_selection(static_cast<SelectionRequest *>(opaque));
}

void dispose_properties_candidate(void *opaque) {
    finish_selection(static_cast<SelectionRequest *>(opaque));
}

void review_selection(SelectionRequest *req) {
    if (!selection_origin_open(req) || obs_source_removed(req->owner_ref)) {
        finish_selection(req);
        return;
    }
    bool duplicate = false;
    if (!req->properties_dialog || !pending_window_available(req, &duplicate)) {
        selection_error(req, !req->properties_dialog ? "Error.PreviewUnavailable" :
                        duplicate ? "Error.DuplicateWindow" : "Error.WindowUnavailable");
        finish_selection(req);
        return;
    }
    // Never copy the candidate into the live settings object. OBS's normal
    // Properties preview draws the real source, so display this private source
    // instead, just in the existing Properties preview area.
    obs_data_t *cfg = obs_data_create();
    defaults(cfg);
    obs_data_t *current = obs_source_get_settings(req->owner_ref);
    obs_data_apply(cfg, current);
    obs_data_release(current);
    obs_data_apply(cfg, req->pending);
    obs_data_set_bool(cfg, "_region_capture_preview_only", true);
    obs_source_t *preview = obs_source_create_private(
        "obs-region-capture", "RegionCapture selection preview", cfg);
    obs_data_release(cfg);
    const QString caption = QString::fromUtf8(obs_module_text("Property.PendingPreview")) +
        QStringLiteral("  ·  X %1, Y %2  ·  %3 × %4")
            .arg(static_cast<int>(obs_data_get_int(req->pending, "region_x")))
            .arg(static_cast<int>(obs_data_get_int(req->pending, "region_y")))
            .arg(static_cast<int>(obs_data_get_int(req->pending, "region_w")))
            .arg(static_cast<int>(obs_data_get_int(req->pending, "region_h")));
    const PropertiesPreviewCallbacks callbacks{
        req, confirm_properties_candidate, dispose_properties_candidate, refresh_properties_candidate};
    const bool staged = preview && stage_region_properties_preview(req->properties_dialog, preview, caption, callbacks);
    obs_source_release(preview);
    if (!staged) {
        selection_error(req, "Error.PreviewUnavailable");
        finish_selection(req);
        return;
    }
    // The dialog owns this request until its OK/Cancel/close or replacement.
    // Allow another drag to replace it; cancelling that drag keeps it intact.
    req->staged_in_properties = true;
    req->holds_selecting = false;
    req->owner->reviewing_dialog = req->properties_dialog;
    req->owner->reviewing.store(true);
    req->owner->selecting.store(false);
    obs_source_update_properties(req->owner_ref);
}

void auto_select_finished(void *opaque, bool accepted, RECT chosen, HWND hwnd, RECT client_rect) {
    auto *req = static_cast<SelectionRequest *>(opaque);
    if (!accepted || !selection_origin_open(req) || obs_source_removed(req->owner_ref)) {
        finish_selection(req);
        return;
    }
    if (!hwnd || !IsWindow(hwnd) ||
        client_rect.right <= client_rect.left || client_rect.bottom <= client_rect.top ||
        chosen.right <= chosen.left || chosen.bottom <= chosen.top) {
        selection_error(req, "Error.WindowUnavailable");
        finish_selection(req);
        return;
    }
    struct dstr title = {}, cls = {}, exe = {};
    ms_get_window_title(&title, hwnd);
    ms_get_window_class(&cls, hwnd);
    ms_get_window_exe(&exe, hwnd);
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    const bool valid = title.array && *title.array && cls.array && *cls.array &&
                       exe.array && *exe.array && pid != 0;
    const bool duplicate = valid && count_identity_windows(title.array, exe.array, false) > 1;
    if (valid && !duplicate) {
        const std::string window_id = encode_field(title.array) + ":" +
            encode_field(cls.array) + ":" + encode_field(exe.array);
        ExistingCaptureMatch match{title.array, cls.array, exe.array, ""};
        obs_enum_sources(find_matching_existing, &match);
        // Build a separate candidate; no live settings are edited here.
        req->pending = obs_data_create();
        obs_data_set_string(req->pending, "target_uuid", match.uuid.c_str());
        obs_data_set_string(req->pending, "auto_window", match.uuid.empty() ? window_id.c_str() : "");
        obs_data_set_string(req->pending, "auto_title", title.array);
        obs_data_set_string(req->pending, "auto_class", cls.array);
        obs_data_set_string(req->pending, "auto_exe", exe.array);
        obs_data_set_int(req->pending, "auto_pid", static_cast<long long>(pid));
        obs_data_set_int(req->pending, "auto_hwnd", static_cast<long long>(reinterpret_cast<intptr_t>(hwnd)));
        // Client pixels, not absolute desktop coordinates: follows movement.
        obs_data_set_int(req->pending, "region_x", std::max(0L, chosen.left - client_rect.left));
        obs_data_set_int(req->pending, "region_y", std::max(0L, chosen.top - client_rect.top));
        obs_data_set_int(req->pending, "region_w",
                         std::clamp(static_cast<int>(chosen.right - chosen.left), 0, 16384));
        obs_data_set_int(req->pending, "region_h",
                         std::clamp(static_cast<int>(chosen.bottom - chosen.top), 0, 16384));
    }
    dstr_free(&title); dstr_free(&cls); dstr_free(&exe);
    if (!req->pending) {
        selection_error(req, duplicate ? "Error.DuplicateWindow" : "Error.WindowUnavailable");
        finish_selection(req);
        return;
    }
    if (req->apply_immediately) {
        if (commit_selection(req)) {
            // A second selection in immediate mode supersedes any prior
            // uncommitted candidate. Never let its OK handler overwrite this.
            discard_region_properties_preview(req->properties_dialog);
            // Preserve normal OBS undo/redo and save semantics: activate the
            // original dialog's real OK button only after a valid commit.
            // If the host UI is unfamiliar, keep the dialog open rather than
            // close an unrelated window or bypass its confirmation logic.
            if (!accept_region_properties_dialog(req->properties_dialog)) {
                obs_source_update_properties(req->owner_ref);
                blog(LOG_INFO, "obs-region-capture: selection applied; finish in OBS Properties");
            }
        }
        finish_selection(req);
    } else {
        review_selection(req); // kept inside the existing Properties dialog
    }
}

void show_auto_selector(void *opaque) {
    auto *req = static_cast<SelectionRequest *>(opaque);
    if (!selection_origin_open(req) || obs_source_removed(req->owner_ref)) {
        finish_selection(req);
        return;
    }
    const auto hint = localized_wide("Selector.Instruction");
    const auto ready = localized_wide(req->apply_immediately ? "Selector.ReadyImmediate"
                                                           : "Selector.ReadyPreview");
    const auto cancel = localized_wide("Selector.Cancel");
    const auto help = localized_wide(req->apply_immediately ? "Selector.HintImmediate"
                                                          : "Selector.HintPreview");
    selector_open_auto(opaque, auto_select_finished,
                       hint.c_str(), ready.c_str(), cancel.c_str(), help.c_str());
}

bool auto_select_clicked(obs_properties_t *, obs_property_t *, void *opaque) {
    auto *s = static_cast<Source *>(opaque);
    if (!s || s->preview_only || s->selecting.exchange(true)) return false;
    auto *ref = obs_source_get_ref(s->owner);
    if (!ref) { s->selecting.store(false); return false; }
    auto *req = new SelectionRequest{s, ref};
    HWND active = GetActiveWindow();
    DWORD parent_pid = 0;
    if (active) GetWindowThreadProcessId(active, &parent_pid);
    if (parent_pid == GetCurrentProcessId()) req->parent = GetAncestor(active, GA_ROOT);
    req->properties_dialog = active_region_properties_dialog(reinterpret_cast<WId>(req->parent));
    req->from_standard_properties = !req->properties_dialog.isNull();
    if (req->properties_dialog)
        req->parent = reinterpret_cast<HWND>(req->properties_dialog->winId());
    if (!req->parent) {
        selection_error(req, "Error.PreviewUnavailable");
        finish_selection(req);
        return false;
    }
    obs_data_t *settings = obs_source_get_settings(ref);
    req->apply_immediately = obs_data_get_bool(settings, "apply_selection_immediately");
    obs_data_release(settings);
    if ((!req->apply_immediately && !req->properties_dialog) ||
        (s->reviewing.load() && s->reviewing_dialog.data() != req->properties_dialog.data())) {
        selection_error(req, "Error.PreviewUnavailable");
        finish_selection(req);
        return false;
    }
    obs_queue_task(OBS_TASK_UI, show_auto_selector, req, false);
    return false;
}

bool clear_standby_clicked(obs_properties_t *, obs_property_t *, void *opaque) {
    auto *s = static_cast<Source *>(opaque);
    if (!s) return false;
    obs_data_t *cfg = obs_source_get_settings(s->owner);
    if (!cfg) return false;
    obs_data_set_string(cfg, "standby_file", "");
    obs_source_update(s->owner, cfg);
    obs_data_release(cfg);
    return true;
}

bool clear_selection_clicked(obs_properties_t *, obs_property_t *, void *opaque) {
    auto *s = static_cast<Source *>(opaque);
    if (!s || s->selecting.load()) return false;
    if (s->reviewing.load()) {
        const auto dialog = active_region_properties_dialog(reinterpret_cast<WId>(GetActiveWindow()));
        if (!dialog || dialog.data() != s->reviewing_dialog.data()) return false;
        discard_region_properties_preview(dialog);
        if (s->reviewing.load()) return false;
    }
    obs_data_t *cfg = obs_source_get_settings(s->owner);
    if (!cfg) return false;
    for (const char *key : {"target_uuid", "auto_window", "auto_title", "auto_class", "auto_exe"})
        obs_data_set_string(cfg, key, "");
    for (const char *key : {"auto_hwnd", "auto_pid", "region_x", "region_y", "region_w", "region_h"})
        obs_data_set_int(cfg, key, 0);
    obs_source_update(s->owner, cfg);
    obs_data_release(cfg);
    request_layout_sync(s);
    return true; // refresh visible properties
}

obs_properties_t *properties(void *data) {
    obs_properties_t *p = obs_properties_create();
    // Shown only while a same-named window keeps the output hidden.
    auto *s = static_cast<Source *>(data);
    if (s && s->reported_ambiguous.load()) {
        obs_property_t *warn = obs_properties_add_text(
            p, "duplicate_warning", obs_module_text("Warning.DuplicateWindow"), OBS_TEXT_INFO);
        obs_property_text_set_info_type(warn, OBS_TEXT_INFO_WARNING);
        obs_property_text_set_info_word_wrap(warn, true);
    }
    obs_property_t *immediate = obs_properties_add_bool(
        p, "apply_selection_immediately", obs_module_text("Property.ApplyImmediately"));
    obs_property_set_long_description(immediate, obs_module_text("Property.ApplyImmediately.Tooltip"));
    obs_properties_add_button(p, "auto_select", obs_module_text("Property.AutoSelect"), auto_select_clicked);
    obs_properties_add_button(p, "clear_selection", obs_module_text("Property.ClearSelection"),
                              clear_selection_clicked);
    obs_properties_add_path(p, "standby_file", obs_module_text("Property.StandbyImage"),
                            OBS_PATH_FILE,
                            "Image files (*.png *.jpg *.jpeg *.bmp *.gif *.tif *.tiff *.webp *.tga);;All files (*.*)",
                            nullptr);
    obs_properties_add_button(p, "clear_standby", obs_module_text("Property.ClearStandby"),
                              clear_standby_clicked);
    // These settings normally edit the live crop immediately. During a
    // pending selection show its coordinates in the preview heading instead,
    // and keep the live numeric controls out of the way until confirmation.
    const bool show_crop_fields = !s || !s->reviewing.load();
    obs_property_set_visible(obs_properties_add_int(p, "region_x", obs_module_text("Property.RegionX"), 0, 16384, 1), show_crop_fields);
    obs_property_set_visible(obs_properties_add_int(p, "region_y", obs_module_text("Property.RegionY"), 0, 16384, 1), show_crop_fields);
    obs_property_set_visible(obs_properties_add_int(p, "region_w", obs_module_text("Property.RegionW"), 0, 16384, 1), show_crop_fields);
    obs_property_set_visible(obs_properties_add_int(p, "region_h", obs_module_text("Property.RegionH"), 0, 16384, 1), show_crop_fields);
    obs_properties_add_bool(p, "include_cursor", obs_module_text("Property.IncludeCursor"));
    obs_property_t *method = obs_properties_add_list(p, "capture_method", obs_module_text("Property.CaptureMethod"),
                                                     OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_INT);
    obs_property_list_add_int(method, obs_module_text("CaptureMethod.Auto"), kMethodAuto);
    obs_property_list_add_int(method, obs_module_text("CaptureMethod.BitBlt"), 1);
    obs_property_list_add_int(method, obs_module_text("CaptureMethod.WGC"), kMethodWgc);
    obs_property_set_long_description(method, obs_module_text("Property.CaptureMethod.Tooltip"));
    if (!s || !s->preview_only) schedule_region_properties_theme();
    return p;
}

void *create(obs_data_t *settings, obs_source_t *owner) {
    auto *s = new Source;
    s->owner = owner;
    s->preview_only = obs_data_get_bool(settings, "_region_capture_preview_only");
    s->selection_revision = obs_data_get_int(settings, "selection_revision");
    update(s, settings);
    refresh_canvas(s);
    auto snap = snapshot(s);
    s->standby_layout.store(wants_standby(snap));
    release_snapshot(snap);
    return s;
}

void destroy(void *ptr) {
    auto *s = static_cast<Source *>(ptr);
    if (!s) return;
    obs_source_t *target = nullptr;
    obs_source_t *standby = nullptr;
    {
        std::lock_guard<std::mutex> lock(s->mutex);
        target = s->target;
        standby = s->standby;
        s->target = nullptr;
        s->standby = nullptr;
    }
    if (target) {
        obs_source_remove_active_child(s->owner, target);
        obs_source_release(target);
    }
    if (standby) {
        if (standby != target)
            obs_source_remove_active_child(s->owner, standby);
        obs_source_release(standby);
    }
    if (s->texrender) {
        obs_enter_graphics();
        gs_texrender_destroy(s->texrender);
        obs_leave_graphics();
    }
    delete s;
}

void release_snapshot(TargetSnapshot &snap) {
    if (snap.source) { obs_source_release(snap.source); snap.source = nullptr; }
    if (snap.standby) { obs_source_release(snap.standby); snap.standby = nullptr; }
}

region_capture::Size native_capture_size(const TargetSnapshot &snap) {
    // A requested crop stays stable even before the hook attaches.
    const uint32_t w = static_cast<uint32_t>(std::max(0, snap.region.w));
    const uint32_t h = static_cast<uint32_t>(std::max(0, snap.region.h));
    if (w && h) return {w, h};
    if (!snap.source) return {w, h};
    const auto crop = bounded(snap.region, obs_source_get_width(snap.source),
                             obs_source_get_height(snap.source));
    return {w ? w : static_cast<uint32_t>(crop.w), h ? h : static_cast<uint32_t>(crop.h)};
}
region_capture::Size native_standby_size(const TargetSnapshot &snap) {
    if (!snap.standby || !is_image(snap.standby) || obs_source_removed(snap.standby)) return {};
    return {obs_source_get_width(snap.standby), obs_source_get_height(snap.standby)};
}
region_capture::Size output_size(Source *s) {
    auto snap = snapshot(s);
    const auto native = s->standby_layout.load() ? native_standby_size(snap) : native_capture_size(snap);
    release_snapshot(snap);
    return fit_size(s, native.w, native.h);
}
uint32_t width(void *data) {
    return data ? output_size(static_cast<Source *>(data)).w : 0;
}
uint32_t height(void *data) {
    return data ? output_size(static_cast<Source *>(data)).h : 0;
}

void render(void *data, gs_effect_t *) {
    auto *s = static_cast<Source *>(data);
    if (!s) return;
    auto snap = snapshot(s);
    obs_source_t *target = snap.source;
    const bool image_mode = s->standby_layout.load();
    // During layout transitions, output transparency rather than a stale frame.
    // A changed original-window identity is handled by wants_standby() and
    // displays the configured standby image, never a guessed replacement.
    if (s->layout_switching.load() || image_mode != wants_standby(snap)) {
        release_snapshot(snap);
        return;
    }
    if (image_mode) {
        const auto native = native_standby_size(snap);
        const auto size = fit_size(s, native.w, native.h);
        // Keep the previous output visible while another range is being
        // selected or reviewed. A candidate is not applied before confirmation.
        if (native.w && native.h && size.w && size.h) {
            gs_matrix_push();
            gs_matrix_scale3f(static_cast<float>(size.w) / native.w,
                              static_cast<float>(size.h) / native.h, 1.0f);
            obs_source_video_render(snap.standby);
            gs_matrix_pop();
        }
        release_snapshot(snap);
        return;
    }
    // Same-named duplicate present: OBS may be showing the other window.
    if (s->ambiguous.load() || !ready_snapshot(snap)) {
        release_snapshot(snap);
        return;
    }
    uint32_t sw = obs_source_get_width(target), sh = obs_source_get_height(target);
    if (!sw || !sh || sw > 16384 || sh > 16384) { release_snapshot(snap); return; }
    Region crop = bounded(snap.region, sw, sh);
    if (crop.w <= 0 || crop.h <= 0) { release_snapshot(snap); return; }

    if (!s->texrender) s->texrender = gs_texrender_create(GS_RGBA, GS_ZS_NONE);
    if (s->texrender) {
        gs_texrender_reset(s->texrender);
        bool rendered = false;
        // Render only the cropped rectangle: the intermediate texture is
        // crop-sized and the projection is offset to the crop origin, so the
        // GPU rasterizes just those pixels (1:1, integer offset, same output
        // as rendering the whole window and cutting it out afterwards).
        // This keeps a small region of a large (e.g. 4K) window cheap.
        const uint32_t cw = static_cast<uint32_t>(crop.w), ch = static_cast<uint32_t>(crop.h);
        if (gs_texrender_begin(s->texrender, cw, ch)) {
            gs_projection_push();
            gs_viewport_push();
            gs_ortho(static_cast<float>(crop.x), static_cast<float>(crop.x + crop.w),
                     static_cast<float>(crop.y), static_cast<float>(crop.y + crop.h), -100.0f, 100.0f);
            struct vec4 transparent = {0.0f, 0.0f, 0.0f, 0.0f};
            gs_clear(GS_CLEAR_COLOR, &transparent, 0.0f, 0);
            obs_source_video_render(target);
            gs_viewport_pop();
            gs_projection_pop();
            gs_texrender_end(s->texrender);
            rendered = true;
        }
        gs_texture_t *texture = rendered ? gs_texrender_get_texture(s->texrender) : nullptr;
        if (texture) {
            gs_effect_t *effect = obs_get_base_effect(OBS_EFFECT_DEFAULT);
            gs_eparam_t *image = effect ? gs_effect_get_param_by_name(effect, "image") : nullptr;
            if (effect && image) {
                gs_effect_set_texture(image, texture);
                const auto native = native_capture_size(snap);
                const auto size = fit_size(s, native.w, native.h);
                gs_matrix_push();
                gs_matrix_scale3f(native.w ? static_cast<float>(size.w) / native.w : 1.0f,
                                  native.h ? static_cast<float>(size.h) / native.h : 1.0f, 1.0f);
                while (gs_effect_loop(effect, "Draw")) {
                    gs_draw_sprite_subregion(texture, 0, 0, 0, cw, ch);
                }
                gs_matrix_pop();
            }
        }
    }
    release_snapshot(snap);
}

void tick(void *data, float seconds) {
    auto *s = static_cast<Source *>(data);
    if (!s) return;
    refresh_canvas(s);
    update_ambiguity(s);
    auto snap = snapshot(s);
    const bool desired = wants_standby(snap);
    release_snapshot(snap);
    s->layout_elapsed += seconds;
    // Reconcile periodically to include items loaded/added after source creation.
    // A no-op reconciliation never blanks the picture or reapplies transforms.
    if (!s->layout_initialized.load() || desired != s->standby_layout.load() ||
        (s->capture_fit_pending.load() && !desired) ||
        s->layout_elapsed >= 1.0f) {
        s->layout_elapsed = 0.0f;
        request_layout_sync(s);
    }
    std::string uuid;
    {
        std::lock_guard<std::mutex> lock(s->mutex);
        if (s->target || s->target_uuid.empty()) return;
        uuid = s->target_uuid;
    }
    obs_source_t *found = obs_get_source_by_uuid(uuid.c_str());
    if (!found) return;
    obs_source_release(found);
    obs_data_t *settings = obs_source_get_settings(s->owner);
    update(s, settings);
    obs_data_release(settings);
}

void enum_active(void *ptr, obs_source_enum_proc_t callback, void *param) {
    auto *s = static_cast<Source *>(ptr);
    if (!s || !callback) return;
    auto snap = snapshot(s);
    if (snap.source) callback(s->owner, snap.source, param);
    if (snap.standby && snap.standby != snap.source)
        callback(s->owner, snap.standby, param);
    release_snapshot(snap);
}

} // namespace

const char *obs_module_description(void) {
    return "One-drag auto window selection with privacy-safe region capture";
}

bool obs_module_load(void) {
    obs_source_info info{};
    // Keep same ID, but disable the old desktop-coordinate behavior. Old instances
    // remain blank until a safe target source is explicitly selected.
    info.id = "obs-region-capture";
    info.type = OBS_SOURCE_TYPE_INPUT;
    info.output_flags = OBS_SOURCE_VIDEO | OBS_SOURCE_CUSTOM_DRAW |
                        OBS_SOURCE_COMPOSITE | OBS_SOURCE_DO_NOT_DUPLICATE;
    info.get_name = display_name;
    info.create = create;
    info.destroy = destroy;
    info.update = update;
    info.get_defaults = defaults;
    info.get_properties = properties;
    info.get_width = width;
    info.get_height = height;
    info.video_render = render;
    info.video_tick = tick;
    info.audio_render = silent_audio_render; // mandatory for OBS_SOURCE_COMPOSITE
    info.enum_active_sources = enum_active;
    info.icon_type = OBS_ICON_TYPE_WINDOW_CAPTURE;
    obs_register_source(&info);
    blog(LOG_INFO, "obs-region-capture: v1.0.1 source fit, independent standby layout loaded");
    return true;
}
