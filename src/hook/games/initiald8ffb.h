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

// Initial D Arcade Stage 8's physics force feedback ([Game.initiald8] FFB_PHYSICS and its
// FFB_PHYSICS_* strengths): effects worked out from the player's car on top of the game's own
// force, as The Fast and the Furious' (rawthrills_ffb.h). 32 bits only
void id8_ffb_install(void);
void id8_ffb_race(int race); // a race made (1), ended (0)
