// Standalone policy checks; no OBS or Windows SDK required.
#include "window-identity.h"
#include <cassert>
#include <iostream>
using region_capture::same_window_identity;
int main() {
    assert(same_window_identity("Target - Chrome", "Chrome_WidgetWin_1",
                                "Target - Chrome", "Chrome_WidgetWin_1"));
    assert(!same_window_identity("Target - Chrome", "Chrome_WidgetWin_1",
                                 "Other tab - Chrome", "Chrome_WidgetWin_1"));
    assert(!same_window_identity("Target - Chrome", "Chrome_WidgetWin_1",
                                 "Target - Chrome", "DifferentClass"));
    assert(!same_window_identity("Target - Chrome", "Chrome_WidgetWin_1",
                                 "", "Chrome_WidgetWin_1"));
    assert(!same_window_identity("Target - Chrome", "Chrome_WidgetWin_1",
                                 "target - Chrome", "Chrome_WidgetWin_1"));
    assert(same_window_identity("日本語のタブ - Chrome", "Chrome_WidgetWin_1",
                                "日本語のタブ - Chrome", "Chrome_WidgetWin_1"));
    std::cout << "6 original-window identity checks passed\n";
}
