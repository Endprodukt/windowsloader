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

#include <SDL3/SDL.h>

// The game's DirectInput effects played by the player's wheel itself, one by one (the game's option
// FFB_DIRECT), in place of their sum sent as a constant force (vdinput.cpp): a shock's shape and a
// vibration of a few milliseconds are then the wheel's own work, and the dampers are played too

// From any thread, at once
void wl_ffb_direct(int on);

// From the controls thread, the one that talks to SDL, at each of its turns: the effects made, changed,
// started and stopped on the wheel as the game does. strength 1 for 100 %. 0: the wheel does not
// play them (the option off, or a wheel that refused one), windowsloader's force is to be sent
int wl_ffb_direct_update(SDL_Haptic *wheel, double strength, int invert);

// The wheel is about to be closed, SDL frees its effects
void wl_ffb_direct_closed(void);
