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
// The physics force feedback of Initial D Arcade Stage 8 (initiald8ffb.h), after rawthrills_ffb.cpp's.
// The game's own force (+0x6dd969 to +0x6de11d, sent to the servoboard) is a centring by the wheel's
// angle, moved to the counter-steer in a drift, a push from a wheel on a wall and a sine for the ground
// under the car: it is kept as it is. Added to it, from the player's car (cMoriCar), each time the game
// has moved it (60 times a second):
// - the steering's weight: a spring growing with the speed, the cornering and the brakes, lighter over a
//   crest and once the front tyres slide (understeer); a damper, heavy at a standstill;
// - the traction: the counter-steer in a slide, the tyres' scrub, the wheels spinning, the
//   front tyres' judder under the brakes;
// - the ground: the asphalt's grain by the suspension's own movement, under each wheel the grass, the
//   leaves, the gutter (pulling to its side) and the slowing strips, the oil's loss of grip;
// - the knocks of the ground: the gutter's edge, its covers, a wheel fallen in it, the road's joints (one
//   axle, then the other), the landings;
// - the engine: its revs, the rev limiter, the gear changes, the turbo's blow-off and the backfire;
// - the impacts: walls, guard rails and cars, from their side by their strength, the scrape along them.
// The events and the ground are the ones the game plays its sounds by ("collision_guard_strong_l",
// "mizootoshi_l", "road_connection"...: +0x6e59f9 to +0x6e6306), so what is felt is what is heard.

#include <windows.h>
#include <mmsystem.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "ffb.h"
#include "game.h"
#include "hooks.h"
#include "initiald8ffb.h"
#include "log.h"
#include "servoboard.h"

#if defined(_M_IX86)

// ------------------------------------------------------------------------------
// The options
// ------------------------------------------------------------------------------

enum
{
    GAIN_STEERING,
    GAIN_DRIFT,
    GAIN_ROAD,
    GAIN_ENGINE,
    GAIN_KERBS,
    GAIN_IMPACTS,
    GAIN_GAME,
    GAINS
};
static const char *const g_gainKeys[GAINS] = {"FFB_PHYSICS_STEERING", "FFB_PHYSICS_DRIFT", "FFB_PHYSICS_ROAD", "FFB_PHYSICS_ENGINE",
                                              "FFB_PHYSICS_KERBS", "FFB_PHYSICS_IMPACTS", "FFB_PHYSICS_GAME"};
static volatile LONG g_on;
static volatile LONG g_gain[GAINS];

static void on_apply(const char *v)
{
    InterlockedExchange(&g_on, wl_parse_bool(v, 0));
}

template <int I> static void gain_apply(const char *v)
{
    int g = v ? atoi(v) : 100;
    InterlockedExchange(&g_gain[I], g < 0 ? 0 : g > 200 ? 200 : g);
}
static void (*const g_gainApply[GAINS])(const char *) = {gain_apply<0>, gain_apply<1>, gain_apply<2>, gain_apply<3>,
                                                         gain_apply<4>, gain_apply<5>, gain_apply<6>};

static float gain(int i)
{
    return (float)g_gain[i] / 100.0f;
}

static void read_options(void)
{
    char v[16];
    wl_game_option("FFB_PHYSICS", v, sizeof v);
    on_apply(v);
    for (int i = 0; i < GAINS; i++)
    {
        wl_game_option(g_gainKeys[i], v, sizeof v);
        g_gainApply[i](v);
    }
}

// ------------------------------------------------------------------------------
// The car: its fields, read after each of its updates
// ------------------------------------------------------------------------------

#define CAR_UPDATE 0x6e3f40 // cMoriCar's update, this in ecx, the time in ms
static const unsigned char g_updateBytes[] = {0x83, 0xec, 0x34, 0x56, 0x8b, 0xf1, 0xe8};

// cMoriCar
enum
{
    CAR_STATE = 0x08,     // a pointer to its state: +0x8 km/h, +0x18 the gas, +0x1c the brake
    CAR_SOUND = 0x28,     // the engine's sound: the player's car has one
    CAR_FRAMES = 0x58,
    CAR_BODY = 0x1018,    // the physics' fields, below
    CAR_EVENT_BITS = 0x1bb0,
    CAR_ENGINE_BITS = 0x1bbc,
    CAR_RACING = 0x1c0c,  // bytes: the race runs, the race is over
    CAR_OVER = 0x1c0d
};
// its physics
enum
{
    BODY_HEIGHT = 0x04,
    BODY_HUB_HEIGHTS = 0xec, // 4 floats: front left, front right, rear left, rear right, as all below
    BODY_TOUCHED = 0x1dc,    // int, a car touched in this update
    BODY_GROUND = 0x1ec,     // 4 bytes: the ground's material under each wheel
    BODY_UNDERSTEER = 0x224, // 0..1, steered more than the front tyres follow
    BODY_START_REVS = 0x7c8, // 0..6000, the gas before the start, dying away after it
    BODY_VELOCITY = 0x7d4,   // x and z, m/s
    BODY_WALL_PUSH = 0x7fc,  // x and z: thrown back by a wall
    BODY_CAR_PUSH = 0x804,   // x and z: thrown back by a car
    BODY_SKID = 0x828,       // 0..1, the tyres' squeal
    BODY_WHEELS = 0x860,     // 4 x 3 floats, where each wheel is
    BODY_WHEEL_SPEEDS = 0x920, // 4 floats, km/h
    BODY_GEAR = 0x9e4,
    BODY_REVS = 0xa1c,       // 0..1 of the dial
    BODY_LIMITER = 0xa3c,    // int, the rev limiter cuts
    BODY_CORNERS = 0xac8     // 4 floats, how hard each corner met a wall or a rail
};

// CAR_EVENT_BITS, each the sound it plays
enum
{
    EV_DRAIN_L = 0x1, // over the gutter's edge
    EV_DRAIN_R = 0x2,
    EV_CAP_L = 0x4, // a gutter's cover
    EV_CAP_R = 0x8,
    EV_OIL_L = 0x10,
    EV_OIL_R = 0x20,
    EV_DROP_L = 0x40, // a wheel dropped in the gutter (mizo-otoshi)
    EV_DROP_R = 0x80,
    EV_LANDING = 0x100,
    EV_LEAVES = 0x400,
    EV_JOINT = 0x800, // a joint of the road (a bridge's)
    EV_RAIL_L = 0x1000,
    EV_RAIL_C = 0x2000,
    EV_RAIL_R = 0x4000,
    EV_WALL_L = 0x8000,
    EV_WALL_C = 0x10000,
    EV_WALL_R = 0x20000,
    EV_RAIL = EV_RAIL_L | EV_RAIL_C | EV_RAIL_R,
    EV_WALL = EV_WALL_L | EV_WALL_C | EV_WALL_R
};
// CAR_ENGINE_BITS
enum
{
    EN_BACKFIRE = 0x2,
    EN_LIMITER = 0x20,
    EN_BLOWOFF = 0x40,
    EN_MISFIRE = 0x80
};

struct Reading
{
    int frames;
    int racing, over;
    unsigned events, engine;
    float velocity[2]; // x, z
    float height, hubs[4];
    float wheels[4][3];
    float wheelSpeeds[4], kmh;
    unsigned char ground[4];
    float understeer, skid, gas, brake, revs, startRevs;
    int gear, limiter;
    int touched;
    float wallPush[2], carPush[2], corners[4];
};

static float clampf(float v, float lo, float hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

static int all_finite(const float *v, int count)
{
    for (int i = 0; i < count; i++)
        if (!isfinite(v[i]))
            return 0;
    return 1;
}

static int read_car(const unsigned char *car, Reading *r)
{
    __try
    {
        if (!*(void *const *)(car + CAR_SOUND))
            return 0;
        const unsigned char *state = **(const unsigned char *const *const *)(car + CAR_STATE);
        const unsigned char *body = *(const unsigned char *const *)(car + CAR_BODY);
        r->frames = *(const int *)(car + CAR_FRAMES);
        r->racing = car[CAR_RACING];
        r->over = car[CAR_OVER];
        r->events = *(const unsigned *)(car + CAR_EVENT_BITS);
        r->engine = *(const unsigned *)(car + CAR_ENGINE_BITS);
        memcpy(r->velocity, body + BODY_VELOCITY, sizeof r->velocity);
        r->height = *(const float *)(body + BODY_HEIGHT);
        memcpy(r->hubs, body + BODY_HUB_HEIGHTS, sizeof r->hubs);
        memcpy(r->wheels, body + BODY_WHEELS, sizeof r->wheels);
        memcpy(r->wheelSpeeds, body + BODY_WHEEL_SPEEDS, sizeof r->wheelSpeeds);
        r->kmh = *(const float *)(state + 0x8);
        r->gas = *(const float *)(state + 0x18);
        r->brake = *(const float *)(state + 0x1c);
        memcpy(r->ground, body + BODY_GROUND, sizeof r->ground);
        r->understeer = *(const float *)(body + BODY_UNDERSTEER);
        r->skid = *(const float *)(body + BODY_SKID);
        r->revs = *(const float *)(body + BODY_REVS);
        r->startRevs = clampf(*(const float *)(body + BODY_START_REVS) / 6000.0f, 0, 1);
        if (!r->racing) // before the start: the gas alone moves the dial
            r->revs = fmaxf(r->revs, r->startRevs);
        r->gear = *(const int *)(body + BODY_GEAR);
        r->limiter = *(const int *)(body + BODY_LIMITER) != 0;
        r->touched = *(const int *)(body + BODY_TOUCHED) != 0;
        memcpy(r->wallPush, body + BODY_WALL_PUSH, sizeof r->wallPush);
        memcpy(r->carPush, body + BODY_CAR_PUSH, sizeof r->carPush);
        memcpy(r->corners, body + BODY_CORNERS, sizeof r->corners);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        return 0;
    }
    if (!(fabsf(r->velocity[0]) < 300 && fabsf(r->velocity[1]) < 300 && fabsf(r->height) < 1e5f))
        return 0;
    // One value not a number would stay in the smoothed ones
    const float single[] = {r->kmh, r->gas, r->brake, r->understeer, r->skid, r->revs, r->startRevs};
    if (!all_finite(r->hubs, 4) || !all_finite(r->wheels[0], 12) || !all_finite(r->wheelSpeeds, 4) || !all_finite(r->wallPush, 2) ||
        !all_finite(r->carPush, 2) || !all_finite(r->corners, 4) || !all_finite(single, sizeof single / sizeof single[0]))
        return 0;
    r->revs = r->revs >= 0 ? fminf(r->revs, 1.1f) : 0;
    r->gas = r->gas >= 0 ? fminf(r->gas, 1) : 0;
    r->brake = r->brake >= 0 ? fminf(r->brake, 1) : 0;
    return 1;
}

// ------------------------------------------------------------------------------
// What the readings tell, kept between them (under g_lock)
// ------------------------------------------------------------------------------

static SRWLOCK g_lock = SRWLOCK_INIT;

// The knocks, each played once from its time on
enum
{
    KNOCK_WALL,
    KNOCK_RAIL,
    KNOCK_CAR,
    KNOCK_DROP,
    KNOCK_DRAIN,
    KNOCK_CAP,
    KNOCK_JOINT,
    KNOCK_LEAVES,
    KNOCK_LANDING,
    KNOCK_BACKFIRE,
    KNOCK_BLOWOFF,
    KNOCK_GEAR,
    KNOCKS
};
static const char *const g_knockNames[KNOCKS] = {"wall", "guard rail", "car", "wheel in the gutter", "gutter's edge", "gutter's cover",
                                                 "road joint", "leaves", "landing", "backfire", "blow-off", "gear"};
struct Knock
{
    int count;
    float strength; // 0..1
    float side;     // the wheel's push, + to the left
};

static struct
{
    int valid;
    DWORD ms; // the last reading's
    Reading last;
    float ahead[2];                  // where the car points, x and z
    float speed, slide, latG, accel; // m/s, degrees (+ the path to the right of where the car points), g, g (+ faster)
    float vertical;                  // g, + pressed on the road, smoothed
    float climb;                     // m/s
    float rough;                     // the hubs' movement against the body, smoothed
    float hubSpeeds[4];
    int hubs;                        // hubSpeeds known
    float contact;                   // a wall or a rail leaned on: 0..1, fading
    float contactSide;
    float shoulder;                  // pushed by a car alongside: -1..1, + to the left
    int sinceWall, sinceCar;         // updates since the last one touched
    float wallPeak, carPeak;
    float oil;                       // 0..1, fading
    Knock knocks[KNOCKS];
} g_s;

static void knock(int kind, float strength, float side)
{
    Knock *k = &g_s.knocks[kind];
    k->count++;
    k->strength = clampf(strength, 0, 1);
    k->side = clampf(side, -1, 1);
    static int logged;
    if (g_on && logged < 100)
    {
        logged++;
        wl_log("initiald8: ffb: %s %.2f, side %.2f (+ left) at %.0f km/h", g_knockNames[kind], k->strength, k->side, g_s.speed * 3.6f);
    }
}

static void take(const Reading *r)
{
    auto &s = g_s;
    const Reading *p = s.valid && r->frames > s.last.frames && r->frames - s.last.frames < 10 ? &s.last : NULL;
    int passed = p ? r->frames - p->frames : 1;
    float dt = (float)passed / 60.0f;

    // The car's right and forward along the ground, from where its wheels are
    float right[2] = {r->wheels[1][0] - r->wheels[0][0], r->wheels[1][2] - r->wheels[0][2]};
    float ahead[2] = {r->wheels[0][0] - r->wheels[2][0], r->wheels[0][2] - r->wheels[2][2]};
    float rn = hypotf(right[0], right[1]), an = hypotf(ahead[0], ahead[1]);
    if (!(rn > 0.5f && rn < 4 && an > 1 && an < 6))
        return; // a car being placed
    for (int i = 0; i < 2; i++)
    {
        right[i] /= rn;
        ahead[i] /= an;
    }
    float was = s.speed;
    s.speed = hypotf(r->velocity[0], r->velocity[1]);
    float lat = r->velocity[0] * right[0] + r->velocity[1] * right[1], lon = r->velocity[0] * ahead[0] + r->velocity[1] * ahead[1];
    s.slide = s.speed > 4 ? atan2f(lat, fabsf(lon)) * 57.29578f : 0;
    unsigned events = p ? r->events & ~p->events : 0, engine = p ? r->engine & ~p->engine : 0;
    if (!p)
    {
        s.latG = s.accel = s.vertical = s.climb = s.rough = s.contact = s.shoulder = s.oil = 0;
        s.hubs = 0;
        s.sinceWall = s.sinceCar = 100;
    }
    else
    {
        float turn = ((ahead[0] - s.ahead[0]) * right[0] + (ahead[1] - s.ahead[1]) * right[1]) / dt;
        s.latG = clampf(fabsf(turn) * s.speed / 9.81f, 0, 4);
        s.accel += (clampf((s.speed - was) / dt / 9.81f, -2, 2) - s.accel) * 0.2f;
        // A dip presses the car on the road, a crest lifts it (the track's slopes are flat faces: smoothed)
        float climb = (r->height - p->height) / dt;
        s.vertical += (clampf((climb - s.climb) / dt / 9.81f, -1.5f, 1.5f) - s.vertical) * 0.12f;
        s.climb = climb;
        // The suspension at work: each hub's speed against their mean, its changes
        float mean = 0, rough = 0;
        for (int w = 0; w < 4; w++)
            mean += (r->hubs[w] - p->hubs[w]) * 0.25f / dt;
        for (int w = 0; w < 4; w++)
        {
            float v = (r->hubs[w] - p->hubs[w]) / dt - mean;
            if (s.hubs)
                rough += fabsf(v - s.hubSpeeds[w]) * (w < 2 ? 0.35f : 0.15f);
            s.hubSpeeds[w] = v;
        }
        s.hubs = 1;
        s.rough += (fminf(rough, 0.4f) - s.rough) * 0.25f;
    }
    memcpy(s.ahead, ahead, sizeof s.ahead);

    // Walls and guard rails: each corner's blow. The wheel pushed as the game's own force pushes it: away
    // from a front corner's, towards a rear one's. A blow when it was touching nothing, or a harder one
    // than the last; otherwise leaned on or scraped along
    float blow = 0, side = 0;
    static const float sides[4] = {-1, 1, 0.45f, -0.45f};
    for (int w = 0; w < 4; w++)
    {
        float c = r->corners[w] > 0 ? fminf(r->corners[w], 1) : 0;
        blow = fmaxf(blow, c);
        side += c * sides[w];
    }
    s.sinceWall += passed;
    s.sinceCar += passed;
    if (p && (r->events & (EV_WALL | EV_RAIL)))
    {
        blow = fmaxf(blow, fminf(hypotf(r->wallPush[0], r->wallPush[1]), 1));
        if (fabsf(side) > 1e-4f)
            side = clampf(side / blow, -1, 1);
        else
            side = (r->events & (EV_WALL_R | EV_RAIL_R) ? 0.5f : 0) - (r->events & (EV_WALL_L | EV_RAIL_L) ? 0.5f : 0);
        // 0.02 a brush, 0.08 a firm one, 0.35 about the hardest
        float strength = sqrtf(blow / 0.35f);
        if ((s.sinceWall > 12 && s.speed > 1.5f) || (blow > 0.03f && blow > s.wallPeak * 1.6f))
            knock(r->events & EV_WALL ? KNOCK_WALL : KNOCK_RAIL, fmaxf(strength, 0.12f), side);
        s.wallPeak = fmaxf(s.wallPeak * 0.95f, blow);
        s.contact = fmaxf(s.contact, clampf(0.35f + strength, 0, 1));
        s.contactSide = side;
        s.sinceWall = 0;
    }
    else
        s.wallPeak *= 0.9f;
    s.contact *= powf(0.80f, (float)passed);

    // A car: thrown back by it, the wheel pushed the way the car is thrown. The push grows over the first
    // updates (0.03 measured shoulder to shoulder), kept up as long as the cars lean on each other
    float shoulder = 0;
    if (p && r->touched)
    {
        float push = hypotf(r->carPush[0], r->carPush[1]);
        float across = push > 1e-4f ? -(r->carPush[0] * right[0] + r->carPush[1] * right[1]) / push : 0;
        if (s.sinceCar > 12 || (push > 0.01f && push > s.carPeak * 1.6f))
        {
            knock(KNOCK_CAR, 0.25f + 0.75f * sqrtf(push / 0.15f), across);
            s.carPeak = push;
        }
        s.carPeak = fmaxf(s.carPeak * 0.98f, push);
        shoulder = across * sqrtf(fminf(push / 0.04f, 1));
        s.sinceCar = 0;
    }
    else
        s.carPeak *= 0.9f;
    s.shoulder += (shoulder - s.shoulder) * 0.15f;

    float pace = clampf(s.speed / 40.0f, 0, 1);
    if (events & (EV_DROP_L | EV_DROP_R)) // drawn down into the gutter's side
        knock(KNOCK_DROP, 0.5f + 0.5f * pace, (events & EV_DROP_L ? 1.0f : 0) - (events & EV_DROP_R ? 1.0f : 0));
    else if (events & (EV_CAP_L | EV_CAP_R))
        knock(KNOCK_CAP, 0.3f + 0.7f * pace, (events & EV_CAP_L ? 1.0f : 0) - (events & EV_CAP_R ? 1.0f : 0));
    else if (events & (EV_DRAIN_L | EV_DRAIN_R))
        knock(KNOCK_DRAIN, 0.3f + 0.7f * pace, (events & EV_DRAIN_L ? 1.0f : 0) - (events & EV_DRAIN_R ? 1.0f : 0));
    if (events & EV_JOINT)
        knock(KNOCK_JOINT, 0.3f + 0.7f * pace, 0);
    if (events & EV_LEAVES)
        knock(KNOCK_LEAVES, 0.3f + 0.7f * pace, 0);
    if (events & EV_LANDING)
        knock(KNOCK_LANDING, 0.4f + 0.6f * pace, 0);
    if (r->events & (EV_OIL_L | EV_OIL_R))
        s.oil = 1;
    else
        s.oil *= powf(0.93f, (float)passed);
    if (engine & (EN_BACKFIRE | EN_MISFIRE))
        knock(KNOCK_BACKFIRE, 1, 0);
    if (engine & EN_BLOWOFF)
        knock(KNOCK_BLOWOFF, 1, 0);
    if (p && r->gear != p->gear && r->gear >= 1 && p->gear >= 1)
        knock(KNOCK_GEAR, 0.6f + 0.4f * r->revs, r->gear > p->gear ? 1.0f : -1.0f); // no side: up or down

    s.last = *r;
    s.ms = timeGetTime();
    s.valid = 1;
}

// ------------------------------------------------------------------------------
// The effects
// ------------------------------------------------------------------------------

struct Out
{
    float constant; // + to the left
    float spring, springCentre, springSaturation;
    float damper;
    float sine;
    int periodMs;
};

static struct
{
    DWORD lastMs;
    unsigned seed;
    float noise;
    float weight, slide, still, revs, revKick, revsLast, enginePhase, scrub, spin, judder, live, push;
    int counts[KNOCKS];
    DWORD knockMs[KNOCKS];
    Knock knocks[KNOCKS];
} g_fx;

// A vibration offered: the strongest of a tick is the one the wheel's sine plays
static void offer_sine(Out *out, float strength, float periodMs)
{
    if (strength <= out->sine || strength <= 0.0f)
        return;
    out->sine = strength;
    out->periodMs = (int)clampf(periodMs, 8.0f, 1000.0f);
}

static float follow(float *v, float to, float dt, float seconds)
{
    return *v += (to - *v) * fminf(dt / seconds, 1.0f);
}

// A knock's push (0..1): in within rise ms, out over fall ms
static float shove(float t, float rise, float fall)
{
    return (1.0f - expf(-t / rise)) * expf(-t / fall);
}

// Nothing kept between the ticks; the knocks already met not played at the next one
static void effects_reset(DWORD now)
{
    memset(&g_fx, 0, sizeof g_fx);
    g_fx.lastMs = now;
    for (int i = 0; i < KNOCKS; i++)
        g_fx.counts[i] = g_s.knocks[i].count;
}

static void effects(DWORD now, Out *out) // under g_lock
{
    auto &s = g_s;
    auto &fx = g_fx;
    memset(out, 0, sizeof *out);
    float dt = fx.lastMs ? clampf((float)(now - fx.lastMs) / 1000.0f, 0.0f, 0.1f) : 0.01f;
    fx.lastMs = now;
    // Faded out with the race over, the game paused, the car gone
    int live = s.valid && !s.last.over && now - s.ms < 200;
    if (!live && fx.live < 0.02f)
    {
        effects_reset(now);
        return;
    }
    follow(&fx.live, live ? 1.0f : 0.0f, dt, live ? 0.15f : 0.10f);
    const Reading *r = &s.last;
    float steering = gain(GAIN_STEERING), drift = gain(GAIN_DRIFT), road = gain(GAIN_ROAD), engine = gain(GAIN_ENGINE);
    float kerbs = gain(GAIN_KERBS), impacts = gain(GAIN_IMPACTS);
    float pace = clampf(s.speed / 50.0f, 0.0f, 1.0f); // 180 km/h: full
    float roll = clampf(s.speed / 15.0f, 0.0f, 1.0f);
    float left = 0.0f;
    fx.seed = fx.seed * 1664525u + 1013904223u;
    float random = (float)(fx.seed >> 8) / (float)(1u << 24) * 2.0f - 1.0f;

    // The ground under the wheels, the front ones the most (the game's materials: x9 the grass, x2 the
    // leaves, 2x the gutter, 14 and 15 the slowing strips)
    float grass[2] = {0, 0}, gutter[2] = {0, 0}, leaves = 0, strips = 0;
    for (int w = 0; w < 4; w++)
    {
        float share = w < 2 ? 0.7f : 0.3f;
        int m = r->ground[w];
        if (m == 0x19 || m == 0x39)
            grass[w & 1] += share;
        else if ((m & 0xF0) == 0x20)
            gutter[w & 1] += share;
        else if (m == 0x12 || m == 0x32)
            leaves += share * 0.5f;
        else if (m == 0x14 || m == 0x15)
            strips += share * 0.5f;
    }
    float loose = fmaxf(grass[0], grass[1]);

    // The steering's weight
    float grip = (1.0f - 0.35f * loose - 0.15f * leaves) * (1.0f - 0.5f * s.oil);
    float under = clampf((r->understeer - 0.05f) / 0.5f, 0.0f, 1.0f) * roll; // the front tyres past their grip: the wheel goes light
    float weight = 0.02f + 0.20f * powf(pace, 0.7f) + 0.12f * clampf(s.latG / 2.5f, 0.0f, 1.0f) + 0.06f * clampf(-s.accel, 0.0f, 1.0f);
    weight *= grip * (1.0f - 0.55f * under) * clampf(1.0f + 0.30f * s.vertical, 0.5f, 1.4f);
    out->spring = steering * follow(&fx.weight, weight, dt, 0.10f);
    float still = clampf(1.0f - s.speed / 4.0f, 0.0f, 1.0f);
    follow(&fx.still, still * still, dt, 0.3f);
    out->damper = steering * (0.03f + 0.07f * pace + 0.28f * fx.still);

    // A slide: the wheel drawn along the car's path, from 8 degrees (the game's tyres corner at up to some
    // 8) to 30; a spin let go. The tyres' scrub as they squeal
    follow(&fx.slide, s.slide, dt, 0.06f);
    float angle = fabsf(fx.slide);
    float slide = clampf((angle - 8.0f) / 22.0f, 0.0f, 1.0f) * clampf((85.0f - angle) / 10.0f, 0.0f, 1.0f) * roll;
    if (slide > 0.0f)
    {
        float counter = fx.slide > 0.0f ? -1.0f : 1.0f; // the path to the right: steer right (-)
        out->spring += drift * 0.12f * slide;
        out->springCentre = counter * fminf(drift, 2.0f) * 0.35f * slide;
        left += counter * drift * 0.14f * slide * grip;
    }
    follow(&fx.scrub, clampf((r->skid - 0.08f) / 0.5f, 0.0f, 1.0f), dt, 0.04f);
    offer_sine(out, drift * 0.13f * fx.scrub * roll * grip, 30.0f - 8.0f * pace);
    // The wheels spinning (a hard start, the gas in a corner)
    float most = 0.0f;
    for (int w = 0; w < 4; w++)
        most = fmaxf(most, r->wheelSpeeds[w] - r->kmh);
    int free = s.contact < 0.05f && s.sinceCar > 20; // against a wall or a car the speeds jump
    float spin = free ? clampf((most - 4.0f) / 25.0f, 0.0f, 1.0f) : 0.0f;
    // the start: the revs given before it, dying away in the game's own count
    spin = fmaxf(spin, r->startRevs * clampf(1.0f - s.speed / 25.0f, 0.0f, 1.0f));
    follow(&fx.spin, r->racing && r->gas > 0.3f ? spin : 0.0f, dt, 0.05f);
    offer_sine(out, drift * 0.22f * fx.spin, 34.0f);
    // Hard on the brakes: the front tyres judder (the game's wheels never lock)
    follow(&fx.judder, r->brake > 0.2f ? r->brake * clampf((-s.accel - 0.4f) / 0.8f, 0.0f, 1.0f) : 0.0f, dt, 0.05f);
    offer_sine(out, drift * 0.12f * fx.judder * roll, 42.0f);

    // The ground
    float grain = clampf(s.rough / 0.20f, 0.0f, 1.0f);
    offer_sine(out, road * roll * (0.010f + 0.015f * pace + 0.05f * grain), 20.0f);
    follow(&fx.noise, random, dt, 0.05f);
    left += road * roll * fx.noise * (0.03f * grain + 0.12f * loose + 0.04f * leaves);
    offer_sine(out, road * roll * loose * 0.18f, 48.0f);
    offer_sine(out, road * roll * leaves * 0.07f, 36.0f);
    left += road * roll * (grass[0] - grass[1]) * 0.08f;
    // the gutter: its concrete rumbling, its edge holding the wheel to its side
    offer_sine(out, road * roll * fmaxf(gutter[0], gutter[1]) * 0.14f, 28.0f);
    left += road * roll * (gutter[0] - gutter[1]) * 0.12f;
    if (strips > 0.0f && s.speed > 1.0f) // one every 60 cm
        offer_sine(out, road * strips * 0.30f, clampf(600.0f / s.speed, 14.0f, 120.0f));

    // The engine: its revs at 7 Hz idling to 16 Hz, light on the move, strong standing (as The Fast and the
    // Furious'); a rev standing rocks the car; the rev limiter. Its wave is made here, in the constant force:
    // the wheel's own sine jumps within its wave at each change of its period, felt as knocks while the revs move
    follow(&fx.revs, r->revs, dt, 0.12f);
    float slow = 1.0f - fminf(s.speed / 6.0f, 1.0f);
    float rise = dt > 0.0f ? (fx.revs - fx.revsLast) / dt : 0.0f;
    if (dt > 0.0f)
        fx.revsLast = fx.revs;
    if (rise > 0.5f)
        fx.revKick += fminf((rise - 0.5f) * 0.8f, 1.6f) * slow * dt;
    fx.revKick = clampf(fx.revKick * expf(-dt / 0.15f), 0.0f, 0.18f);
    left += engine * fx.revKick;
    float revs = clampf(fx.revs, 0.0f, 1.0f);
    fx.enginePhase = fmodf(fx.enginePhase + dt * (7.0f + 9.0f * revs), 1.0f);
    left += engine * ((0.012f + 0.010f * revs + 0.010f * r->gas * revs) * (1.0f - 0.6f * pace) + (0.015f + 0.115f * revs) * fx.still) * sinf(fx.enginePhase * 2.0f * 3.14159265f);
    if (r->limiter || (r->engine & EN_LIMITER))
        offer_sine(out, engine * 0.06f, 50.0f);

    // The knocks
    for (int i = 0; i < KNOCKS; i++)
    {
        if (fx.counts[i] != s.knocks[i].count)
        {
            fx.counts[i] = s.knocks[i].count;
            // The same blow still growing: stronger, not from its start again
            if (!(fx.knockMs[i] && now - fx.knockMs[i] < 100 && i <= KNOCK_CAR))
                fx.knockMs[i] = now ? now : 1;
            fx.knocks[i] = s.knocks[i];
        }
        if (!fx.knockMs[i])
            continue;
        float t = (float)(now - fx.knockMs[i]), k = fx.knocks[i].strength, side = fx.knocks[i].side;
        if (t > 900.0f)
        {
            fx.knockMs[i] = 0;
            continue;
        }
        float push = fabsf(side) > 0.15f ? side : 0.3f; // straight in: the wheel jolted all the same
        switch (i)
        {
        case KNOCK_WALL: // concrete: hard, short, a low thud
            left += impacts * (0.15f + 0.75f * k) * push * shove(t, 8.0f, 130.0f);
            offer_sine(out, impacts * (0.10f + 0.65f * k) * expf(-t / 130.0f), 52.0f);
            break;
        case KNOCK_RAIL: // a rail gives, then rings
            left += impacts * (0.12f + 0.60f * k) * push * shove(t, 18.0f, 170.0f);
            offer_sine(out, impacts * (0.10f + 0.45f * k) * expf(-t / 190.0f), 26.0f);
            break;
        case KNOCK_CAR: // its weight: slower, longer
            left += impacts * (0.20f + 0.65f * k) * push * shove(t, 22.0f, 220.0f);
            offer_sine(out, impacts * (0.15f + 0.45f * k) * expf(-t / 160.0f), 50.0f);
            break;
        case KNOCK_DROP:
            left += kerbs * 0.50f * k * side * shove(t, 10.0f, 110.0f);
            offer_sine(out, kerbs * 0.45f * k * expf(-t / 90.0f), 45.0f);
            break;
        case KNOCK_DRAIN:
            left += kerbs * 0.26f * k * side * shove(t, 8.0f, 70.0f);
            offer_sine(out, kerbs * 0.24f * k * expf(-t / 60.0f), 30.0f);
            break;
        case KNOCK_CAP:
            left += kerbs * 0.18f * k * side * shove(t, 6.0f, 45.0f);
            offer_sine(out, kerbs * 0.26f * k * expf(-t / 50.0f), 22.0f);
            break;
        case KNOCK_JOINT: // the front axle, then the rear one, 2.4 m behind
        {
            float behind = t - 2400.0f / fmaxf(s.speed, 3.0f);
            offer_sine(out, kerbs * 0.28f * k * expf(-t / 35.0f), 28.0f);
            if (behind > 0.0f)
                offer_sine(out, kerbs * 0.18f * k * expf(-behind / 35.0f), 28.0f);
            break;
        }
        case KNOCK_LEAVES:
            offer_sine(out, road * 0.12f * k * expf(-t / 90.0f), 20.0f);
            break;
        case KNOCK_LANDING: // a thud, the wheel's weight back
            offer_sine(out, kerbs * 0.45f * k * expf(-t / 100.0f), 45.0f);
            out->damper += kerbs * 0.2f * k * expf(-t / 150.0f);
            break;
        case KNOCK_BACKFIRE:
            offer_sine(out, engine * 0.14f * expf(-t / 35.0f), 18.0f);
            break;
        case KNOCK_BLOWOFF:
            offer_sine(out, engine * 0.07f * expf(-t / 80.0f), 14.0f);
            break;
        // The drivetrain's thump, to no side (80 ms, two waves, harder down a gear), and the car's weight: forward
        // while the drive is cut (the steering heavier), back as it pulls again up a gear (lighter)
        case KNOCK_GEAR:
        {
            float up = side > 0.0f ? 1.0f : 0.0f;
            offer_sine(out, engine * (0.60f - 0.12f * up) * k * (t < 50.0f ? 1.0f : expf(-(t - 50.0f) / 20.0f)), 40.0f);
            float nose = t < 140.0f ? sinf(t * 3.14159265f / 140.0f) : t < 440.0f ? -0.6f * up * sinf((t - 140.0f) * 3.14159265f / 300.0f) : 0.0f;
            out->spring *= 1.0f + engine * 0.35f * k * nose;
            break;
        }
        }
    }
    // Shoulder to shoulder with a car
    left += impacts * 0.16f * s.shoulder;
    offer_sine(out, impacts * 0.08f * fabsf(s.shoulder) * roll, 38.0f);
    // Along a wall or a rail: its scrape, held off it
    follow(&fx.push, s.contact * s.contactSide, dt, 0.05f);
    left += impacts * 0.14f * fx.push * roll;
    offer_sine(out, impacts * s.contact * roll * (0.07f + 0.13f * pace), r->events & EV_RAIL ? 18.0f : 26.0f);

    out->constant = clampf(left * fx.live, -1.0f, 1.0f);
    out->spring = clampf(out->spring * fx.live, 0.0f, 1.0f);
    out->springCentre = clampf(out->springCentre, -1.0f, 1.0f);
    out->springSaturation = clampf(out->spring * 1.6f, 0.0f, 1.0f);
    out->damper = clampf(out->damper * fx.live, 0.0f, 1.0f);
    out->sine = clampf(out->sine * fx.live, 0.0f, 1.0f);

    // The clamps let a value that is not a number through to the wheel: none of the effects then, all started anew
    const float sent[] = {out->constant, out->spring, out->springCentre, out->springSaturation, out->damper, out->sine};
    if (!all_finite(sent, sizeof sent / sizeof sent[0]))
    {
        memset(out, 0, sizeof *out);
        effects_reset(now);
        s.valid = 0;
    }
}

// ------------------------------------------------------------------------------
// The thread: the effects played with the game's own force
// ------------------------------------------------------------------------------

static WlServoboardOutput g_game; // what the game asks of its servoboard, under g_lock

static int game_output(const WlServoboardOutput *o)
{
    AcquireSRWLockExclusive(&g_lock);
    g_game = *o;
    ReleaseSRWLockExclusive(&g_lock);
    return g_on;
}

static float quantize(float v)
{
    return floorf(v * 1000.0f + 0.5f) / 1000.0f;
}

static DWORD WINAPI id8_ffb_thread(void *)
{
    int was = 0;
    float sent = 2;
    Out last;
    memset(&last, 0, sizeof last);
    for (;; Sleep(was ? 8 : 50))
    {
        int on = g_on != 0;
        const int changed = on != was; // the three effects sent once, a zero too: the game's own are still playing
        if (changed)
        {
            wl_log("initiald8: physics force feedback %s", on ? "on" : "off");
            if (on) // its ticks: Windows' timer at 1 ms while on (15.6 ms by default)
                timeBeginPeriod(1);
            else
            {
                timeEndPeriod(1);
                wl_servoboard_play_again(); // the game's own force alone again
            }
            sent = 2;
            memset(&last, 0, sizeof last);
            was = on;
        }
        if (!on)
            continue;
        Out o;
        AcquireSRWLockExclusive(&g_lock);
        WlServoboardOutput game = g_game;
        effects(timeGetTime(), &o);
        ReleaseSRWLockExclusive(&g_lock);
        float own = gain(GAIN_GAME);
        offer_sine(&o, (float)game.sine * own, (float)game.periodMs);
        o.damper = clampf(o.damper + (float)game.damper * own, 0.0f, 1.0f);
        if (game.spring != 0 && o.spring == 0) // outside a race; none of its races sends one
        {
            o.spring = clampf((float)game.spring * own, 0.0f, 1.0f);
            o.springCentre = (float)game.springCentre;
            o.springSaturation = (float)game.springSaturation;
        }
        o.sine = clampf(o.sine, 0.0f, 1.0f);
        float f = quantize(clampf((float)game.torque * own + o.constant, -1.0f, 1.0f));
        if (changed || f != sent)
        {
            wl_ffb_set(f);
            sent = f;
        }
        // Sent when changed enough to be felt, as rawthrills_ffb.cpp's
        if (changed || fabsf(o.spring - last.spring) >= 0.005f || fabsf(o.springCentre - last.springCentre) >= 0.005f || fabsf(o.damper - last.damper) >= 0.005f ||
            ((o.spring == 0) != (last.spring == 0)) || ((o.damper == 0) != (last.damper == 0)) || ((o.springCentre == 0) != (last.springCentre == 0)))
        {
            wl_ffb_set_conditions(quantize(o.spring), quantize(o.springCentre), quantize(o.springSaturation), quantize(o.damper));
            last.spring = o.spring;
            last.springCentre = o.springCentre;
            last.damper = o.damper;
        }
        if (changed || fabsf(o.sine - last.sine) >= 0.003f || ((o.sine == 0) != (last.sine == 0)) || (o.sine > 0 && abs(o.periodMs - last.periodMs) * 10 > last.periodMs))
        {
            wl_ffb_set_vibration(quantize(o.sine), o.periodMs);
            last.sine = o.sine;
            last.periodMs = o.periodMs;
        }
    }
}

// ------------------------------------------------------------------------------
// The hook
// ------------------------------------------------------------------------------

static volatile LONG g_race;
static void(__fastcall *oCarUpdate)(void *car, void *edx, unsigned ms);

static void __fastcall car_update(void *car, void *edx, unsigned ms)
{
    oCarUpdate(car, edx, ms);
    if (!g_race)
        return;
    Reading r;
    if (!read_car((const unsigned char *)car, &r))
        return;
    static int started;
    if (!started) // the game's options are read by now
    {
        started = 1;
        read_options();
        wl_servoboard_output(game_output);
        HANDLE thread = CreateThread(NULL, 0, id8_ffb_thread, NULL, 0, NULL);
        if (thread)
            CloseHandle(thread);
        else
            wl_servoboard_output(NULL);
    }
    AcquireSRWLockExclusive(&g_lock);
    take(&r);
    ReleaseSRWLockExclusive(&g_lock);
}

void id8_ffb_race(int race)
{
    InterlockedExchange(&g_race, race);
    AcquireSRWLockExclusive(&g_lock);
    g_s.valid = 0;
    ReleaseSRWLockExclusive(&g_lock);
}

void id8_ffb_install(void)
{
    unsigned char *base = (unsigned char *)GetModuleHandleW(NULL);
    const IMAGE_NT_HEADERS *nt = (const IMAGE_NT_HEADERS *)(base + ((const IMAGE_DOS_HEADER *)base)->e_lfanew);
    if (nt->OptionalHeader.SizeOfImage <= CAR_UPDATE + 0x4000 || memcmp(base + CAR_UPDATE, g_updateBytes, sizeof g_updateBytes))
    {
        wl_log("initiald8: unexpected code of its player's car: no physics force feedback");
        return;
    }
    wl_game_option_hooks("FFB_PHYSICS", on_apply, NULL);
    for (int i = 0; i < GAINS; i++)
        wl_game_option_hooks(g_gainKeys[i], g_gainApply[i], NULL);
    if (wl_hook_code(base + CAR_UPDATE, (void *)car_update, (void **)&oCarUpdate, "Initial D 8's player car update"))
        wl_log("initiald8: physics force feedback available (FFB_PHYSICS)");
}

#endif
