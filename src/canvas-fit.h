// Region Capture - OBS Studio plugin
// Copyright (C) 2026 ninniku4410
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace region_capture {
struct Size { uint32_t w = 0, h = 0; };

inline float canvas_fit_scale(uint32_t w, uint32_t h, uint32_t cw, uint32_t ch) {
    if (!w || !h || !cw || !ch) return 1.0f;
    return static_cast<float>(std::min({1.0, static_cast<double>(cw) / w,
                                      static_cast<double>(ch) / h}));
}

// Integer arithmetic avoids rounding past the canvas edge. Limit each side
// to at least one pixel for an extremely narrow but valid source.
inline Size canvas_fit_size(uint32_t w, uint32_t h, uint32_t cw, uint32_t ch) {
    if (!w || !h || !cw || !ch || (w <= cw && h <= ch)) return {w, h};
    if (static_cast<uint64_t>(cw) * h <= static_cast<uint64_t>(ch) * w)
        return {cw, std::max(1u, static_cast<uint32_t>(static_cast<uint64_t>(h) * cw / w))};
    return {std::max(1u, static_cast<uint32_t>(static_cast<uint64_t>(w) * ch / h)), ch};
}
// Limit an existing ordinary (unrotated, positive-scale) scene transform
// when the user explicitly selects an oversized region. Manual bounds and
// group transforms remain under OBS control.
struct AxisFit { double scale, pos; };
inline AxisFit fit_axis(double extent, double scale, double pos, double align, double canvas) {
    const double drawn = extent * scale;
    if (drawn <= 0 || canvas <= 0) return {scale, pos};
    const double offset = drawn * align;
    return {scale, std::clamp(pos, offset, std::max(offset, canvas - drawn + offset))};
}
inline double limit_scale(double w, double h, double cw, double ch) {
    if (w <= 0 || h <= 0 || cw <= 0 || ch <= 0) return 1.0;
    return std::min({1.0, cw / w, ch / h});
}
inline bool use_standby(bool target_configured, bool target_closed) {
    return !target_configured || target_closed;
}
} // namespace region_capture
