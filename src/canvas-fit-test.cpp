// Region Capture - OBS Studio plugin
// Copyright (C) 2026 ninniku4410
// SPDX-License-Identifier: GPL-2.0-or-later
// Standalone, platform-independent policy/size tests, not part of the DLL.
#include "canvas-fit.h"
#include "window-identity.h"
#include <cassert>
#include <iostream>
using namespace region_capture;
void check(uint32_t w,uint32_t h,uint32_t cw,uint32_t ch,uint32_t ew,uint32_t eh) {
    auto r=canvas_fit_size(w,h,cw,ch);
    assert(r.w==ew && r.h==eh);
}
int main() {
    check(3840,2160,1920,1080,1920,1080);
    check(2560,1440,1920,1080,1920,1080);
    check(1920,1080,1920,1080,1920,1080);
    check(800,600,1920,1080,800,600);
    check(1440,2560,1920,1080,607,1080);
    check(3000,1000,1920,1080,1920,640);
    check(3840,2160,3840,2160,3840,2160);
    check(1920,1080,1080,1920,1080,607);
    check(0,1080,1920,1080,0,1080);
    check(1920,1080,0,1080,1920,1080);
    check(4000,3000,1920,1080,1440,1080); // image independent of capture
    check(1,16000,1920,1080,1,1080);
    check(16000,1,1920,1080,1920,1);
    check(1921,1080,1920,1080,1920,1079);
    assert(use_standby(false,false));
    assert(use_standby(false,true));
    assert(!use_standby(true,false)); // temporary hook interruption stays transparent
    assert(use_standby(true, !same_window_identity("Original", "Browser", "Other", "Browser"))); // tab detach
    assert(use_standby(true,true));
    assert(limit_scale(3840,2160,1920,1080)==0.5);
    assert(limit_scale(800,600,1920,1080)==1.0);
    assert(fit_axis(1920,1,50,0,1920).pos==0);
    assert(fit_axis(1920,1,50,0.5,1920).pos==960);
    assert(fit_axis(800,1,150,0,1920).pos==150);
    assert(fit_axis(800,1,-10,0,1920).pos==0);
    assert(fit_axis(800,1,1500,0,1920).pos==1120);
    for(unsigned w=1;w<8000;w+=37) for(unsigned h=1;h<8000;h+=43) {
        auto r=canvas_fit_size(w,h,1920,1080);
        assert(r.w<=w && r.h<=h && r.w<=1920 && r.h<=1080 && r.w && r.h);
    }
    std::cout << "25 explicit checks and exhaustive sampled size bounds passed\n";
}
