/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Copyright 2026 the ScarletNX contributors */
#include "mouse_look.h"

#include <math.h>

/* A count's deflection at sensitivity 50 */
#define MOUSE_LOOK_GAIN 0.012
#define MOUSE_LOOK_SHOT_NS 140000000ull
#define MOUSE_LOOK_Y (1ull << 3)
#define MOUSE_LOOK_ZR (1ull << 9)

void mouse_look_motion(MouseLook* m, double dx, double dy, int sensitivity, int invert_y) {
    double g, r;
    if (sensitivity < 1) sensitivity = 1;
    if (sensitivity > 100) sensitivity = 100;
    g = MOUSE_LOOK_GAIN * sensitivity / 50.0;
    m->x += dx * g;
    m->y += (invert_y ? dy : -dy) * g;
    r = hypot(m->x, m->y);
    if (r > 1) {
        m->x /= r;
        m->y /= r;
    }
}

void mouse_look_take(MouseLook* m, double dt, int32_t* x, int32_t* y) {
    double r = hypot(m->x, m->y), out;
    if (r < 0.004) { /* at rest: no floor, or the camera would never stop */
        m->x = m->y = 0;
        return;
    }
    out = (MOUSE_LOOK_FLOOR + (1 - MOUSE_LOOK_FLOOR) * r) / r;
    *x += (int32_t)lround(m->x * out * 32767);
    *y += (int32_t)lround(m->y * out * 32767);
    if (dt < 0) dt = 0;
    if (dt > 0.25) dt = 0.25;
    out = exp(-dt / MOUSE_LOOK_SETTLE);
    m->x *= out;
    m->y *= out;
}

uint64_t mouse_look_bit(int binding) {
    static const int bit[13] = {-1, 0, 1, 2, 3, 6, 7, 8, 9, 10, 11, 4, 5};
    return binding < 1 || binding > 12 ? 0 : 1ull << bit[binding];
}

static int mouse_look_index(uint32_t button) { return button == 1 ? 0 : button == 2 ? 1 : button == 4 ? 2 : -1; }

uint64_t mouse_look_buttons(const MouseLook* m, const int bind[3], uint64_t now_ns) {
    uint64_t b = 0;
    for (int i = 0; i < 3; i++)
        if (m->held & (1u << i)) b |= mouse_look_bit(bind[i]);
    if (now_ns < m->fire_until) b &= ~(MOUSE_LOOK_ZR | MOUSE_LOOK_Y);
    return b;
}

void mouse_look_button(MouseLook* m, uint32_t button, int down, const int bind[3], uint64_t now_ns) {
    int i = mouse_look_index(button);
    if (i < 0) return;
    if (!down) {
        m->held &= ~(1u << i);
        return;
    }
    /* the bow is drawn by another button of the mouse's, and this one attacks: the arrow goes as ZR is let go */
    if (mouse_look_bit(bind[i]) == MOUSE_LOOK_Y && (mouse_look_buttons(m, bind, now_ns) & MOUSE_LOOK_ZR))
        m->fire_until = now_ns + MOUSE_LOOK_SHOT_NS;
    m->held |= 1u << i;
}

void mouse_look_reset(MouseLook* m) {
    m->x = m->y = 0;
    m->held = 0;
    m->fire_until = 0;
}
