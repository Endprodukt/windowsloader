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

// Windows' general volume left to the user. A cabinet's game is alone on its PC and sets it from its own
// test menu (Batman, IAudioEndpointVolume: 0 as it starts, then 43 %), and it would stay so after the
// game. What a game asks of it goes to the game's own volume in Windows' mixer instead; what it reads
// back is what it asked, or Windows' real one before it asks anything.

#include <windows.h>
#include <math.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <audiopolicy.h>

#include "hooks.h"
#include "log.h"

enum // IMMDevice's and IAudioEndpointVolume's methods, in their tables
{
    DEVICE_ACTIVATE = 3,
    VOLUME_SET_LEVEL = 6,
    VOLUME_SET_SCALAR,
    VOLUME_GET_LEVEL,
    VOLUME_GET_SCALAR,
    VOLUME_SET_CHANNEL_LEVEL,
    VOLUME_SET_CHANNEL_SCALAR,
    VOLUME_GET_CHANNEL_LEVEL,
    VOLUME_GET_CHANNEL_SCALAR,
    VOLUME_SET_MUTE,
    VOLUME_GET_MUTE,
    VOLUME_STEP_UP = 17,
    VOLUME_STEP_DOWN,
};

static volatile LONG g_asked; // the game set a volume, g_level
static volatile LONG g_level; // in hundredths of a percent
static volatile LONG g_muteAsked, g_muted;

static int from_game(void *caller)
{
    return !wl_busy() && !wl_is_system_caller(caller);
}

static float level_now(void)
{
    return (float)g_level / 10000.0f;
}

// The game's session of the default output: the one its sound plays in, made here when it has none yet
static HRESULT game_session(ISimpleAudioVolume **out)
{
    IMMDeviceEnumerator *e = NULL;
    IMMDevice *dev = NULL;
    IAudioSessionManager *m = NULL;
    wl_busy_enter();
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), NULL, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), (void **)&e);
    if (SUCCEEDED(hr))
        hr = e->GetDefaultAudioEndpoint(eRender, eConsole, &dev);
    if (SUCCEEDED(hr))
        hr = dev->Activate(__uuidof(IAudioSessionManager), CLSCTX_ALL, NULL, (void **)&m);
    if (SUCCEEDED(hr))
        hr = m->GetSimpleAudioVolume(NULL, FALSE, out);
    wl_busy_leave();
    if (m)
        m->Release();
    if (dev)
        dev->Release();
    if (e)
        e->Release();
    return hr;
}

static HRESULT give_level(const char *what, float level)
{
    level = level >= 0 ? (level <= 1 ? level : 1) : 0; // not a number: 0
    InterlockedExchange(&g_level, (LONG)(level * 10000 + 0.5f));
    InterlockedExchange(&g_asked, 1);
    ISimpleAudioVolume *v = NULL;
    HRESULT hr = game_session(&v);
    if (SUCCEEDED(hr))
    {
        hr = v->SetMasterVolume(level, NULL);
        v->Release();
    }
    static volatile LONG told;
    if (InterlockedIncrement(&told) <= 10)
        wl_log("sound: the game sets Windows' general volume (%s) to %.0f%%: given to its own volume in the mixer -> 0x%08lx, Windows' left alone",
               what, level * 100, (unsigned long)hr);
    return S_OK; // as the game expects, its sound playing at the mixer's level if that failed
}

static HRESULT(STDMETHODCALLTYPE *oSetLevel)(IAudioEndpointVolume *, float, LPCGUID);
static HRESULT STDMETHODCALLTYPE hSetLevel(IAudioEndpointVolume *v, float db, LPCGUID context)
{
    return from_game(WL_CALLER) ? give_level("dB", powf(10.0f, db / 20.0f)) : oSetLevel(v, db, context);
}

static HRESULT(STDMETHODCALLTYPE *oSetScalar)(IAudioEndpointVolume *, float, LPCGUID);
static HRESULT STDMETHODCALLTYPE hSetScalar(IAudioEndpointVolume *v, float level, LPCGUID context)
{
    return from_game(WL_CALLER) ? give_level("level", level) : oSetScalar(v, level, context);
}

static HRESULT(STDMETHODCALLTYPE *oSetChannelLevel)(IAudioEndpointVolume *, UINT, float, LPCGUID);
static HRESULT STDMETHODCALLTYPE hSetChannelLevel(IAudioEndpointVolume *v, UINT channel, float db, LPCGUID context)
{
    return from_game(WL_CALLER) ? give_level("a channel's dB", powf(10.0f, db / 20.0f)) : oSetChannelLevel(v, channel, db, context);
}

static HRESULT(STDMETHODCALLTYPE *oSetChannelScalar)(IAudioEndpointVolume *, UINT, float, LPCGUID);
static HRESULT STDMETHODCALLTYPE hSetChannelScalar(IAudioEndpointVolume *v, UINT channel, float level, LPCGUID context)
{
    return from_game(WL_CALLER) ? give_level("a channel's level", level) : oSetChannelScalar(v, channel, level, context);
}

static float db_now(void)
{
    return g_level > 0 ? 20.0f * log10f(level_now()) : -96.0f;
}

static HRESULT(STDMETHODCALLTYPE *oGetLevel)(IAudioEndpointVolume *, float *);
static HRESULT STDMETHODCALLTYPE hGetLevel(IAudioEndpointVolume *v, float *db)
{
    if (!db || !g_asked || !from_game(WL_CALLER))
        return oGetLevel(v, db);
    *db = db_now();
    return S_OK;
}

static HRESULT(STDMETHODCALLTYPE *oGetScalar)(IAudioEndpointVolume *, float *);
static HRESULT STDMETHODCALLTYPE hGetScalar(IAudioEndpointVolume *v, float *level)
{
    if (!level || !g_asked || !from_game(WL_CALLER))
        return oGetScalar(v, level);
    *level = level_now();
    return S_OK;
}

static HRESULT(STDMETHODCALLTYPE *oGetChannelLevel)(IAudioEndpointVolume *, UINT, float *);
static HRESULT STDMETHODCALLTYPE hGetChannelLevel(IAudioEndpointVolume *v, UINT channel, float *db)
{
    if (!db || !g_asked || !from_game(WL_CALLER))
        return oGetChannelLevel(v, channel, db);
    *db = db_now();
    return S_OK;
}

static HRESULT(STDMETHODCALLTYPE *oGetChannelScalar)(IAudioEndpointVolume *, UINT, float *);
static HRESULT STDMETHODCALLTYPE hGetChannelScalar(IAudioEndpointVolume *v, UINT channel, float *level)
{
    if (!level || !g_asked || !from_game(WL_CALLER))
        return oGetChannelScalar(v, channel, level);
    *level = level_now();
    return S_OK;
}

static HRESULT(STDMETHODCALLTYPE *oSetMute)(IAudioEndpointVolume *, BOOL, LPCGUID);
static HRESULT STDMETHODCALLTYPE hSetMute(IAudioEndpointVolume *v, BOOL mute, LPCGUID context)
{
    if (!from_game(WL_CALLER))
        return oSetMute(v, mute, context);
    InterlockedExchange(&g_muted, mute != FALSE);
    InterlockedExchange(&g_muteAsked, 1);
    ISimpleAudioVolume *s = NULL;
    HRESULT hr = game_session(&s);
    if (SUCCEEDED(hr))
    {
        hr = s->SetMute(mute, NULL);
        s->Release();
    }
    static volatile LONG told;
    if (InterlockedIncrement(&told) <= 5)
        wl_log("sound: the game turns Windows' general sound %s: its own in the mixer -> 0x%08lx, Windows' left alone", mute ? "off" : "on",
               (unsigned long)hr);
    return S_OK;
}

static HRESULT(STDMETHODCALLTYPE *oGetMute)(IAudioEndpointVolume *, BOOL *);
static HRESULT STDMETHODCALLTYPE hGetMute(IAudioEndpointVolume *v, BOOL *mute)
{
    if (!mute || !g_muteAsked || !from_game(WL_CALLER))
        return oGetMute(v, mute);
    *mute = g_muted != 0;
    return S_OK;
}

static HRESULT step(IAudioEndpointVolume *v, float by)
{
    float level = level_now();
    if (!g_asked && FAILED(oGetScalar(v, &level)))
        level = 1;
    return give_level("a step", level + by);
}

static HRESULT(STDMETHODCALLTYPE *oStepUp)(IAudioEndpointVolume *, LPCGUID);
static HRESULT STDMETHODCALLTYPE hStepUp(IAudioEndpointVolume *v, LPCGUID context)
{
    return from_game(WL_CALLER) ? step(v, 0.02f) : oStepUp(v, context);
}

static HRESULT(STDMETHODCALLTYPE *oStepDown)(IAudioEndpointVolume *, LPCGUID);
static HRESULT STDMETHODCALLTYPE hStepDown(IAudioEndpointVolume *v, LPCGUID context)
{
    return from_game(WL_CALLER) ? step(v, -0.02f) : oStepDown(v, context);
}

static void hook_volume(IAudioEndpointVolume *v)
{
    static volatile LONG done;
    if (InterlockedExchange(&done, 1))
        return;
    void **vt = vtable_of(v);
    // The reads first: a step reads Windows' own level through them
    wl_hook_code(vt[VOLUME_GET_SCALAR], (void *)hGetScalar, (void **)&oGetScalar, "IAudioEndpointVolume::GetMasterVolumeLevelScalar");
    wl_hook_code(vt[VOLUME_GET_LEVEL], (void *)hGetLevel, (void **)&oGetLevel, "IAudioEndpointVolume::GetMasterVolumeLevel");
    wl_hook_code(vt[VOLUME_GET_CHANNEL_LEVEL], (void *)hGetChannelLevel, (void **)&oGetChannelLevel, "IAudioEndpointVolume::GetChannelVolumeLevel");
    wl_hook_code(vt[VOLUME_GET_CHANNEL_SCALAR], (void *)hGetChannelScalar, (void **)&oGetChannelScalar,
                 "IAudioEndpointVolume::GetChannelVolumeLevelScalar");
    wl_hook_code(vt[VOLUME_GET_MUTE], (void *)hGetMute, (void **)&oGetMute, "IAudioEndpointVolume::GetMute");
    wl_hook_code(vt[VOLUME_SET_LEVEL], (void *)hSetLevel, (void **)&oSetLevel, "IAudioEndpointVolume::SetMasterVolumeLevel");
    wl_hook_code(vt[VOLUME_SET_SCALAR], (void *)hSetScalar, (void **)&oSetScalar, "IAudioEndpointVolume::SetMasterVolumeLevelScalar");
    wl_hook_code(vt[VOLUME_SET_CHANNEL_LEVEL], (void *)hSetChannelLevel, (void **)&oSetChannelLevel, "IAudioEndpointVolume::SetChannelVolumeLevel");
    wl_hook_code(vt[VOLUME_SET_CHANNEL_SCALAR], (void *)hSetChannelScalar, (void **)&oSetChannelScalar,
                 "IAudioEndpointVolume::SetChannelVolumeLevelScalar");
    wl_hook_code(vt[VOLUME_SET_MUTE], (void *)hSetMute, (void **)&oSetMute, "IAudioEndpointVolume::SetMute");
    wl_hook_code(vt[VOLUME_STEP_UP], (void *)hStepUp, (void **)&oStepUp, "IAudioEndpointVolume::VolumeStepUp");
    wl_hook_code(vt[VOLUME_STEP_DOWN], (void *)hStepDown, (void **)&oStepDown, "IAudioEndpointVolume::VolumeStepDown");
}

static HRESULT(STDMETHODCALLTYPE *oActivate)(IMMDevice *, REFIID, DWORD, PROPVARIANT *, void **);
static HRESULT STDMETHODCALLTYPE hActivate(IMMDevice *dev, REFIID iid, DWORD ctx, PROPVARIANT *params, void **out)
{
    int game = from_game(WL_CALLER);
    HRESULT hr = oActivate(dev, iid, ctx, params, out);
    if (SUCCEEDED(hr) && out && *out && game && (iid == __uuidof(IAudioEndpointVolume) || iid == __uuidof(IAudioEndpointVolumeEx)))
        hook_volume((IAudioEndpointVolume *)*out);
    return hr;
}

void wl_volume_enumerator(void *enumerator)
{
    static volatile LONG done;
    IMMDevice *dev = NULL;
    if (done || FAILED(((IMMDeviceEnumerator *)enumerator)->GetDefaultAudioEndpoint(eRender, eConsole, &dev)) || !dev)
        return; // no output: none to change
    if (!InterlockedExchange(&done, 1))
        wl_hook_code(vtable_of(dev)[DEVICE_ACTIVATE], (void *)hActivate, (void **)&oActivate, "IMMDevice::Activate");
    dev->Release();
}
