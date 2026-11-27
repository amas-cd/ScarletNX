/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Copyright 2026 the ScarletNX contributors */
/* The mouse as player one's right stick (mouse_look=1): moving it turns the camera, and its buttons press buttons of the
   game's. The arithmetic alone, with no SDL in it, so that a test runs it. */
#ifndef SNX_MOUSE_LOOK_H
#define SNX_MOUSE_LOOK_H

#include <stdint.h>

typedef struct {
    double x, y;         /* the stick's deflection, each axis in -1..1, up positive */
    uint32_t held;       /* the mouse's buttons held: 1 left, 2 right, 4 middle */
    uint64_t fire_until; /* a shot: until then (ns) the bow's button reads let go */
} MouseLook;

/* The smallest deflection a moving mouse gives, above the dead zone a game cuts around a stick's centre */
#define MOUSE_LOOK_FLOOR 0.16
/* How long a deflection takes to fall to 1/e once the mouse has stopped, in seconds */
#define MOUSE_LOOK_SETTLE 0.045

/* What the mouse moved, in its counts (dy down positive, as SDL gives it). sensitivity is 1..100, 50 the middle */
void mouse_look_motion(MouseLook* m, double dx, double dy, int sensitivity, int invert_y);
/* One poll, dt seconds after the last: adds the deflection to a stick (-32767..32767 an axis), then lets it decay */
void mouse_look_take(MouseLook* m, double dt, int32_t* x, int32_t* y);
/* A button of the mouse (1 left, 2 right, 4 middle) pressed or let go. bind[3] is what left, right and middle press
   (mouse_look_bit's numbers). A press of the Y button while ZR is held shoots: ZR reads let go for a moment */
void mouse_look_button(MouseLook* m, uint32_t button, int down, const int bind[3], uint64_t now_ns);
/* The npad buttons the mouse holds now */
uint64_t mouse_look_buttons(const MouseLook* m, const int bind[3], uint64_t now_ns);
/* A binding's npad bit: 0 none, 1 A, 2 B, 3 X, 4 Y, 5 L, 6 R, 7 ZL, 8 ZR, 9 Plus, 10 Minus, 11 left stick, 12 right stick */
uint64_t mouse_look_bit(int binding);
/* The mouse is let go: nothing held, the stick at rest */
void mouse_look_reset(MouseLook* m);

#endif
