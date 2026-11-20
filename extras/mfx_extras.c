#include "mfx_extras.h"
#include <stdlib.h>

#define CIMGUI_DEFINE_ENUMS_AND_STRUCTS
#include "cimgui.h"

void addSomeElements(int num) {
    for (int i = 0; i < num; i++) {
        int x = rand() % 620;
        int y = rand() % 460;
        ImVec2 a;
        a.x = x;
        a.y = y;
        ImVec2 b;
        b.x = a.x + 20;
        b.y = a.y + 20;
        ImU32 col = (rand() << 8) | 0x000000ff;
        ImDrawList_AddRectFilled(igGetWindowDrawList(), a, b, col, 0.0f, 0);
    }
}

// Usage:
// local igio = ig.GetIO()

// ffi.cdef[[
// void addSomeElements()
// ]]
// local extras = ffi.load("libmfx_extras.so")
// ...
// extras.addSomeElements()