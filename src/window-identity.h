// Region Capture - original-window title/class identity policy
// Copyright (C) 2026 ninniku4410
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <string_view>

namespace region_capture {
// Compare original window identity exactly. Never accept another tab/window
// merely because it belongs to the same executable or browser process.
inline bool same_window_identity(std::string_view original_title,
                                 std::string_view original_class,
                                 std::string_view observed_title,
                                 std::string_view observed_class) {
    return original_title == observed_title && original_class == observed_class;
}
} // namespace region_capture
