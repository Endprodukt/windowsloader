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

#include <windows.h>
#include <math.h>
#include <string.h>

#include <SDL3/SDL.h>

#include "ffb.h"
#include "ffbdirect.h"
#include "log.h"
#include "pause.h"
#include "vdinput.h"

#define MAX_PLAYED 32

struct Played
{
    unsigned id; // the game's effect, 0: free
    int effect;  // SDL's, -1: not on the wheel
    unsigned starts;
    int running, left; // started and not at its end; at its end, which the wheel is left to reach
    DWORD failed;      // when the wheel last refused a change, 0: none
    int refused; // a damper, an inertia or a friction the wheel does not have
    SDL_HapticEffect sent;
};

static volatile LONG g_on, g_again; // the option; just ticked: a wheel that refused is asked again
static int g_refused;                // a force refused by the open wheel
static Played g_played[MAX_PLAYED];

void wl_ffb_direct(int on)
{
    if (on)
        InterlockedExchange(&g_again, 1);
    if (InterlockedExchange(&g_on, on ? 1 : 0) != (on ? 1 : 0))
        wl_log("ffb: the game's effects %s (FFB_DIRECT)", on ? "sent to the wheel, which plays them" : "summed as one force");
}

void wl_ffb_direct_closed(void)
{
    g_refused = 0;
    for (int i = 0; i < MAX_PLAYED; i++)
    {
        g_played[i].effect = -1;
        g_played[i].running = g_played[i].left = g_played[i].refused = 0;
        g_played[i].failed = 0;
    }
}

static void take_off(SDL_Haptic *wheel, Played *p)
{
    if (p->effect >= 0)
        SDL_DestroyHapticEffect(wheel, p->effect);
    p->effect = -1;
    p->running = p->left = 0;
    p->failed = 0;
}

static int endless(const WlPlayedEffect *e)
{
    return e->durationMs == INFINITE || e->iterations == INFINITE;
}

static Uint32 times(const WlPlayedEffect *e)
{
    // SDL's infinite length is 71 minutes once in DirectInput's microseconds: played again at its end
    return endless(e) ? SDL_HAPTIC_INFINITY : e->iterations;
}

static Sint16 level16(double v)
{
    return (Sint16)((v > 1 ? 1 : v < -1 ? -1 : v) * 32767);
}

static Uint16 ms16(unsigned ms)
{
    return (Uint16)(ms > 65535 ? 65535 : ms);
}

static int is_condition(int kind)
{
    return kind >= WL_PLAYED_SPRING;
}

// SDL's effect, along the wheel's axis. The way it pushes is in its direction, where the force comes
// from (controls.cpp), not in its level: a shock of level 0 is all in its envelope, which has no sign
static void describe(SDL_HapticEffect *e, const WlPlayedEffect *p, const WlFfbGains *gains, double strength, int invert)
{
    static const Uint16 types[] = {SDL_HAPTIC_CONSTANT, SDL_HAPTIC_RAMP,         SDL_HAPTIC_SQUARE, SDL_HAPTIC_SINE,    SDL_HAPTIC_TRIANGLE, SDL_HAPTIC_SAWTOOTHUP,
                                   SDL_HAPTIC_SAWTOOTHDOWN, SDL_HAPTIC_SPRING, SDL_HAPTIC_DAMPER, SDL_HAPTIC_INERTIA,  SDL_HAPTIC_FRICTION};
    memset(e, 0, sizeof *e);
    double k = p->gain * strength *
               (p->kind <= WL_PLAYED_RAMP ? gains->constant : p->kind < WL_PLAYED_SPRING ? gains->sine : p->kind == WL_PLAYED_SPRING ? gains->spring : gains->damper);
    if (!is_condition(p->kind) && (wl_paused() || !p->push))
        k = 0; // under the settings menu, a vibration would last as long as it is open
    Sint32 from = (p->push > 0) == !invert ? -1 : 1;
    Uint16 delay = ms16(p->delayMs);
    Uint32 length = p->durationMs == INFINITE ? SDL_HAPTIC_INFINITY : p->durationMs;
    Uint16 attackLevel = (Uint16)level16(p->attackLevel * k), fadeLevel = (Uint16)level16(p->fadeLevel * k);
    switch (p->kind)
    {
    case WL_PLAYED_CONSTANT:
        e->constant.direction.type = SDL_HAPTIC_CARTESIAN;
        e->constant.direction.dir[0] = from;
        e->constant.length = length;
        e->constant.delay = delay;
        e->constant.level = level16(p->level * k);
        e->constant.attack_length = ms16(p->attackMs);
        e->constant.attack_level = attackLevel;
        e->constant.fade_length = ms16(p->fadeMs);
        e->constant.fade_level = fadeLevel;
        break;
    case WL_PLAYED_RAMP:
        e->ramp.direction.type = SDL_HAPTIC_CARTESIAN;
        e->ramp.direction.dir[0] = from;
        e->ramp.length = length;
        e->ramp.delay = delay;
        e->ramp.start = level16(p->level * k);
        e->ramp.end = level16(p->levelEnd * k);
        e->ramp.attack_length = ms16(p->attackMs);
        e->ramp.attack_level = attackLevel;
        e->ramp.fade_length = ms16(p->fadeMs);
        e->ramp.fade_level = fadeLevel;
        break;
    case WL_PLAYED_SQUARE:
    case WL_PLAYED_SINE:
    case WL_PLAYED_TRIANGLE:
    case WL_PLAYED_SAWTOOTH_UP:
    case WL_PLAYED_SAWTOOTH_DOWN:
        e->periodic.direction.type = SDL_HAPTIC_CARTESIAN;
        e->periodic.direction.dir[0] = from;
        e->periodic.length = length;
        e->periodic.delay = delay;
        e->periodic.period = ms16(p->periodMs > 0 ? p->periodMs : 1);
        e->periodic.magnitude = level16(p->level * k);
        e->periodic.offset = level16(p->offset * k);
        e->periodic.phase = (Uint16)p->phase;
        e->periodic.attack_length = ms16(p->attackMs);
        e->periodic.attack_level = attackLevel;
        e->periodic.fade_length = ms16(p->fadeMs);
        e->periodic.fade_level = fadeLevel;
        break;
    default:
        // Against the wheel's own place or speed: FFB_Invert, the motor's way, leaves them
        e->condition.direction.type = SDL_HAPTIC_CARTESIAN;
        e->condition.direction.dir[0] = 1;
        e->condition.length = length;
        e->condition.delay = delay;
        e->condition.right_coeff[0] = level16(p->rightCoefficient * k);
        e->condition.left_coeff[0] = level16(p->leftCoefficient * k);
        e->condition.right_sat[0] = (Uint16)(level16(p->rightMost * k) * 2);
        e->condition.left_sat[0] = (Uint16)(level16(p->leftMost * k) * 2);
        e->condition.deadband[0] = (Uint16)(level16(p->deadBand) * 2);
        e->condition.center[0] = level16(p->centre);
        break;
    }
    e->type = types[p->kind];
}

// On the wheel, room made when it is full: a wheel holds few effects, a game makes them all at its start
static int put_on(SDL_Haptic *wheel, Played *p, const SDL_HapticEffect *e)
{
    if (!(SDL_GetHapticFeatures(wheel) & e->type))
    {
        SDL_SetError("not among its effects");
        return 0;
    }
    p->effect = SDL_CreateHapticEffect(wheel, e);
    for (int i = 0; i < MAX_PLAYED && p->effect < 0; i++)
        if (g_played[i].id && g_played[i].effect >= 0 && !g_played[i].running)
        {
            take_off(wheel, &g_played[i]);
            p->effect = SDL_CreateHapticEffect(wheel, e);
        }
    return p->effect >= 0;
}

static int start(SDL_Haptic *wheel, Played *p, const SDL_HapticEffect *e, Uint32 iterations)
{
    if (p->effect < 0)
    {
        if (!put_on(wheel, p, e))
            return 0;
    }
    else if (memcmp(e, &p->sent, sizeof *e))
        SDL_UpdateHapticEffect(wheel, p->effect, e);
    p->sent = *e;
    p->failed = 0;
    if (SDL_RunHapticEffect(wheel, p->effect, iterations))
        return 1;
    // The wheel lost to another program: SDL takes it back in an update alone
    SDL_UpdateHapticEffect(wheel, p->effect, e);
    return SDL_RunHapticEffect(wheel, p->effect, iterations);
}

// A change of an effect under way. Refused (the wheel lost to another program): asked again every
// 100 ms, and an endless effect then started again, which a wheel taken back no longer plays
static void change(SDL_Haptic *wheel, Played *p, const SDL_HapticEffect *e, const WlPlayedEffect *g)
{
    DWORD now = GetTickCount() | 1;
    if (!memcmp(e, &p->sent, sizeof *e) || (p->failed && now - p->failed < 100))
        return;
    if (!SDL_UpdateHapticEffect(wheel, p->effect, e))
    {
        p->failed = now;
        return;
    }
    p->sent = *e;
    if (p->failed && endless(g))
        SDL_RunHapticEffect(wheel, p->effect, times(g));
    p->failed = 0;
}

int wl_ffb_direct_update(SDL_Haptic *wheel, double strength, int invert)
{
    if (InterlockedExchange(&g_again, 0))
        g_refused = 0;
    int on = g_on && !g_refused;
    static WlPlayedEffect effects[MAX_PLAYED];
    int n = on ? wl_vdinput_effects(effects, MAX_PLAYED) : 0;
    WlFfbGains gains;
    wl_ffb_gains(&gains);

    // The effects the game let go, all of them once the option is off
    for (int i = 0; i < MAX_PLAYED; i++)
    {
        Played *p = &g_played[i];
        int there = 0;
        for (int j = 0; j < n && !there; j++)
            there = effects[j].id == p->id;
        if (p->id && !there)
        {
            take_off(wheel, p);
            memset(p, 0, sizeof *p);
            p->effect = -1;
        }
    }
    for (int j = 0; j < n; j++)
    {
        const WlPlayedEffect *g = &effects[j];
        Played *p = NULL;
        for (int i = 0; i < MAX_PLAYED && !p; i++)
            if (g_played[i].id == g->id)
                p = &g_played[i];
        for (int i = 0; i < MAX_PLAYED && !p; i++)
            if (!g_played[i].id)
            {
                p = &g_played[i];
                memset(p, 0, sizeof *p);
                p->id = g->id;
                p->effect = -1;
            }
        if (!p || p->refused)
            continue;
        SDL_HapticEffect e;
        describe(&e, g, &gains, strength, invert);
        if (!g->playing || g->over)
        {
            // One at its end is left to the wheel, whose clock is not exactly this one; but not when the
            // game has just brought that end forward, which the wheel does not know (SDL's effects
            // all have their length and their delay at the same place)
            if (p->running && g->playing && e.constant.length == p->sent.constant.length && e.constant.delay == p->sent.constant.delay)
                p->left = 1;
            else if (p->running || (p->left && !g->playing))
            {
                SDL_StopHapticEffect(wheel, p->effect);
                p->left = 0;
            }
            p->running = 0;
            p->starts = g->starts;
            continue;
        }
        // Under way on a wheel just opened: one without an end is started, the others are past their shock
        int fresh = p->starts != g->starts || (!p->running && endless(g));
        if (!fresh)
        {
            if (p->running)
                change(wheel, p, &e, g);
            continue;
        }
        p->starts = g->starts;
        p->left = 0;
        p->running = start(wheel, p, &e, times(g));
        if (p->running)
            continue;
        if (g->kind > WL_PLAYED_SPRING)
        {
            wl_log("ffb: %s has no %s effect (%s): left out", SDL_GetHapticName(wheel), g->name, SDL_GetError());
            take_off(wheel, p);
            p->refused = 1;
            continue;
        }
        wl_log("ffb: %s refuses a %s effect (%s): the game's effects summed as one force", SDL_GetHapticName(wheel), g->name, SDL_GetError());
        for (int i = 0; i < MAX_PLAYED; i++)
            take_off(wheel, &g_played[i]);
        g_refused = 1;
        return 0;
    }
    return on;
}
