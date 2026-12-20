// Standalone policy test; no OBS or Windows SDK required.
#include "auto-capture-method.h"
#include <cassert>
#include <iostream>
using region_capture::private_capture_method;
int main() {
    assert(private_capture_method(0, true) == 2);  // Prefer WGC when available.
    assert(private_capture_method(0, false) == 0); // Keep OBS Auto on older hosts.
    assert(private_capture_method(1, true) == 1);  // Explicit BitBlt is respected.
    assert(private_capture_method(1, false) == 1);
    assert(private_capture_method(2, true) == 2);  // Explicit WGC is respected.
    assert(private_capture_method(2, false) == 2); // OBS itself handles unsupported WGC.
    std::cout << "6 automatic capture selection checks passed\n";
}
