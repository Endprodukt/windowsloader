// windowsloader - runs Windows arcade games with emulated cabinet hardware
// Copyright (C) 2026 Benjamin Maurin - njz3
// License: GNU General Public License version 3 (GPL v3)
//
// This program is free software: you can redistribute it and/or modify it under the terms of
// the GNU General Public License version 3 as published by the Free Software Foundation.
// It is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
// the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the LICENSE
// file for the full text. The author reserves the right to change the license of this code.
//
// Code taken from MAME, linuxloader, sm2-emu, Flycast or segatools stays under the license of
// its own project; such code is marked with its origin.

#pragma once

// A DirectInput joystick played by windowsloader, for an I/O board the game reads through
// DirectInput (Daytona Championship USA's "SEGA IO Controller"). Once a game module registers
// it, it is the only game controller the game's DirectInput lists: the PC's own pads and wheels,
// vJoy among them, stay hidden from the game (windowsloader reads them itself, controls.cpp).
// Opening it gives the game a device whose state the module fills.

#define WL_VDINPUT_AXES 6

struct WlVirtualJoystick
{
    const char *name;        // product and instance name the game looks for
    unsigned short vid, pid; // for DIPROP_VIDPID and the product GUID
    int buttons;             // up to 32
    // The state now: axes X, Y, Z, Rx, Ry, Rz in 0..65535 (scaled to the range the game sets),
    // buttons 0 or 1. With ffb, asked by the controls thread too
    void (*fill)(unsigned short axes[WL_VDINPUT_AXES], unsigned char *buttons);
    // 1: a force feedback wheel (X its steering, low values to the left): the effects the game
    // creates on it are played as windowsloader's force (wl_ffb_set_parts), or by the player's wheel
    // itself (ffbdirect.h)
    int ffb;
};

void wl_vdinput_register(const WlVirtualJoystick *joy);
int wl_vdinput_active(void);
int wl_vdinput_ffb(void); // the joystick is a force feedback wheel
void wl_vdinput_tick(int paused); // from the controls thread: the force of the game's effects now

// The game's effects as it describes them, for a wheel that plays them by itself
enum
{
    WL_PLAYED_CONSTANT,
    WL_PLAYED_RAMP,
    WL_PLAYED_SQUARE,
    WL_PLAYED_SINE,
    WL_PLAYED_TRIANGLE,
    WL_PLAYED_SAWTOOTH_UP,
    WL_PLAYED_SAWTOOTH_DOWN,
    WL_PLAYED_SPRING,
    WL_PLAYED_DAMPER,
    WL_PLAYED_INERTIA,
    WL_PLAYED_FRICTION
};

struct WlPlayedEffect
{
    unsigned id; // never given twice
    int kind;
    const char *name;
    unsigned starts;   // how many times the game started it
    int playing, over; // started and not stopped by the game; its duration past
    unsigned durationMs, iterations; // INFINITE possible
    unsigned delayMs;                // from its start by the game to its force
    double gain;                     // 0 to 1, for all its levels
    // The way a constant, a ramp or a periodic force pushes: 1 right, -1 left, 0 neither. Apart from its
    // levels, -1 to 1: a shock of level 0 is all in its envelope, which has no sign
    int push;
    double level, levelEnd, offset; // a constant's, a wave's, a ramp's start; a ramp's end; a wave's middle
    int phase, periodMs;            // a wave's, hundredths of a degree
    double attackLevel, fadeLevel;  // 0 to 1, the envelope (both times 0: none)
    unsigned attackMs, fadeMs;
    // The conditions, the wheel's half travel 1, > 0 its right
    double centre, deadBand, rightCoefficient, leftCoefficient, rightMost, leftMost;
};

int wl_vdinput_effects(WlPlayedEffect *out, int most);

// For dinputhook.cpp
#ifdef DIRECTINPUT_VERSION
void wl_vdinput_instance(DIDEVICEINSTANCEA *out);
void wl_vdinput_instance_w(DIDEVICEINSTANCEW *out);
int wl_vdinput_is_ours(REFGUID instance);
IDirectInputDevice8A *wl_vdinput_create(void);
IDirectInputDevice8W *wl_vdinput_create_w(void); // the Unicode interface, the same device
// DirectInput 7's (ANSI): its device type, the same device (whose methods are at the same places)
void wl_vdinput_instance_legacy(DIDEVICEINSTANCEA *out);
IDirectInputDevice8A *wl_vdinput_create_legacy(void);
// The mouse given when the PC has none (vmouse.cpp): an IDirectInputDevice8A, or W when unicode
void *wl_vmouse_create(int unicode);
void wl_vmouse_instance(DIDEVICEINSTANCEA *out); // what the enumeration says of it
void wl_vmouse_instance_w(DIDEVICEINSTANCEW *out);
#endif
