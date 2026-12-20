// Region Capture automatic Window Capture backend policy.
// Copyright (C) 2026 ninniku4410
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

namespace region_capture {

// User setting: 0 Automatic, 1 BitBlt, 2 WGC.
// WGC availability comes from the OBS Window Capture method properties.
// OBS Automatic is retained if WGC is not offered on this installation.
// This is a preference policy, NOT a pixel-based black-frame detector.
constexpr long long private_capture_method(long long requested, bool wgc_available) {
    return requested == 0 ? (wgc_available ? 2 : 0) : requested;
}

} // namespace region_capture
