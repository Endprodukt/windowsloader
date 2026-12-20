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

#include <stdint.h>

// Daytona USA's Model 2 drive board: its program, EPR-16488A, simulated interrupt by interrupt as
// Supermodel simulates it (Src/Model2/ClutchProgramSim.cpp, CDaytonaProgram, njz3's Supermodel
// fork; Supermodel: The Supermodel Team, GPL v3 or later; itself from sm2-emu's DaytonaBoard), fed
// with the game's commands and the wheel's position, its motor byte averaged over each call as
// Supermodel averages it over a frame (Model2DriveBoard.cpp), with the cabinet's panel spring. The
// games made again from Model 2 programs that still send its commands: Daytona Championship USA
// (daytona.cpp), Sega Racing Classic (ringedge.cpp).
// At its start the board calibrates (its DIP switch 4 off, as Supermodel sets it): it drives the wheel one
// way then the other, harder and harder until it moves, to add what a heavy wheel needs to every force.

struct WlM2Program
{
    int64_t time, busyUntil; // Z80 cycles
    struct
    {
        int64_t at;
        uint8_t port, value;
    } write[4];
    uint8_t writes, shown46, shown23;
    uint16_t loops, ticks, wait;
    uint8_t pending, dip, step, power, breakawayDown, calibFailed, ready, testMode, oscillating, breakaway, wheel, centre, offCentre,
        powerRamp, way, side, enabled, basePower, dipPower, boost, reply, cmdRx, effect, swings, centredFor, port46, port23;
};

struct WlM2Board
{
    WlM2Program p;
    double cycles;         // Z80 cycles run, against the next interrupt's
    double next;           // the next interrupt's
    int dip;               // the switches the program was started with (DRIVE_DIP)
    int started, told;     // the program started; its calibration told
    double lastDeflection; // for the brake
    double lastTorque, lastBrake; // the last means, for a call with no interrupt
};

// A board started at the next call, with that call's switches
void wl_m2_board_init(WlM2Board *b);

// One step, ms milliseconds after the last: the command, the wheel (deflection -32767..32767, > 0
// to the right), the race mirrored (the wheel the game reads turned over), the board's switches
// (DRIVE_DIP 0..7; Supermodel's ForceFeedbackStrength is DRIVE_DIP + 1)
// and the panel's spring (PANEL_SPRING, percent of Sega Rally's strongest torque). The forces to
// play, -1..1, > 0 pushing left (wl_ffb_set_parts')
void wl_m2_board_play(WlM2Board *b, unsigned char command, double deflection, int mirrored, double ms, int dip, int panel, double *torque,
                      double *spring, double *brake);
