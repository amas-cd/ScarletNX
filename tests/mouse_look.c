/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Copyright 2026 the ScarletNX contributors */
/* mouse_look's arithmetic: the sensitivity, the floor above a game's dead zone, the settling, the bow's shot */
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "nx/runtime/platform/mouse_look.h"

int main(void) {
    static const int totk[3] = {4, 8, 7}; /* left Y, right ZR, middle ZL */
    MouseLook m = {0};
    int32_t x = 0, y = 0, x50, was;
    /* at rest the stick is left alone */
    mouse_look_take(&m, 0.004, &x, &y);
    assert(x == 0 && y == 0);
    /* the smallest movement is past the floor, and right is right, down is down */
    mouse_look_motion(&m, 1, 1, 50, 0);
    mouse_look_take(&m, 0.004, &x, &y);
    assert(x > 0 && y < 0);
    assert(hypot(x, y) >= MOUSE_LOOK_FLOOR * 32767 - 2);
    /* invert_y turns the vertical axis only */
    mouse_look_reset(&m);
    x = y = 0;
    mouse_look_motion(&m, 1, 1, 50, 1);
    mouse_look_take(&m, 0.004, &x, &y);
    assert(x > 0 && y > 0);
    /* a higher sensitivity turns further for the same movement, and it is clamped to 1..100 */
    mouse_look_reset(&m);
    x50 = y = 0;
    mouse_look_motion(&m, 20, 0, 50, 0);
    mouse_look_take(&m, 0.004, &x50, &y);
    mouse_look_reset(&m);
    x = y = 0;
    mouse_look_motion(&m, 20, 0, 100, 0);
    mouse_look_take(&m, 0.004, &x, &y);
    assert(x > x50);
    mouse_look_reset(&m);
    was = x;
    x = y = 0;
    mouse_look_motion(&m, 20, 0, 1000, 0);
    mouse_look_take(&m, 0.004, &x, &y);
    assert(x == was);
    /* a great movement stays inside the stick's circle */
    mouse_look_reset(&m);
    x = y = 0;
    mouse_look_motion(&m, 100000, 100000, 100, 0);
    mouse_look_take(&m, 0.004, &x, &y);
    assert(hypot(x, y) <= 32768);
    /* once the mouse stops the stick falls a little each poll, and comes to rest */
    mouse_look_reset(&m);
    mouse_look_motion(&m, 40, 0, 50, 0);
    was = 40000;
    for (int i = 0; i < 400; i++) {
        x = y = 0;
        mouse_look_take(&m, 0.004, &x, &y);
        assert(x <= was);
        if (i == 2) assert(x > 0); /* not at once */
        was = x;
    }
    assert(x == 0);
    /* it adds to what the pad gives, and takes nothing from it */
    mouse_look_reset(&m);
    x = 1000;
    y = -500;
    mouse_look_take(&m, 0.004, &x, &y);
    assert(x == 1000 && y == -500);
    mouse_look_motion(&m, 10, 0, 50, 0);
    mouse_look_take(&m, 0.004, &x, &y);
    assert(x > 1000 && y == -500);
    /* the buttons: left Y, right ZR, middle ZL */
    mouse_look_reset(&m);
    mouse_look_button(&m, 1, 1, totk, 0);
    assert(mouse_look_buttons(&m, totk, 0) == 1ull << 3);
    mouse_look_button(&m, 1, 0, totk, 0);
    mouse_look_button(&m, 4, 1, totk, 0);
    assert(mouse_look_buttons(&m, totk, 0) == 1ull << 8);
    mouse_look_button(&m, 4, 0, totk, 0);
    /* the bow: right held draws, a left click lets ZR go for a moment (the arrow), then the bow is drawn again */
    mouse_look_button(&m, 2, 1, totk, 1000);
    assert(mouse_look_buttons(&m, totk, 1000) == 1ull << 9);
    mouse_look_button(&m, 1, 1, totk, 2000);
    assert(mouse_look_buttons(&m, totk, 3000) == 0);
    mouse_look_button(&m, 1, 0, totk, 4000);
    assert(mouse_look_buttons(&m, totk, 1000000000ull) == 1ull << 9);
    /* a binding of none presses nothing */
    assert(mouse_look_bit(0) == 0 && mouse_look_bit(13) == 0 && mouse_look_bit(8) == 1ull << 9);
    puts("mouse_look: ok");
    return 0;
}
