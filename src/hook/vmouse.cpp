// windowsloader - runs Windows arcade games with emulated cabinet hardware
// Copyright (C) 2026 Benjamin Maurin - njz3
// License: GNU General Public License version 3 (GPL v3)
//
// This program is free software: you can redistribute it and/or modify it under the terms of
// the GNU General Public License version 3 as published by the Free Software Foundation.
// It is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
// the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the LICENSE
// file for the full text. The author reserves the right to change the license of this code.

// The DirectInput mouse given to a game when the PC has none (vdinput.h): a cabinet without a
// mouse fails CreateDevice(GUID_SysMouse) with DIERR_DEVICENOTREG, and a game that wants one stops
// (D1GP Arcade: "Could not set create the mouse device"), and its enumeration lists none, which stops
// a game that takes its devices from there (Wasteland Racers 2071: "Unable to bind key to MOUSE_X!").
// This one never moves and has no button pressed; its methods succeed, and it describes itself as
// Windows' own mouse does: three axes (the wheel the third) and five buttons.

#define DIRECTINPUT_VERSION 0x0800
#include <windows.h>
#include <dinput.h>
#include <new>
#include <string.h>

#include "vdinput.h"

static void copy_name(char *out, size_t size, const char *in)
{
    strncpy_s(out, size, in, _TRUNCATE);
}
static void copy_name(WCHAR *out, size_t size, const char *in)
{
    MultiByteToWideChar(CP_ACP, 0, in, -1, out, (int)size);
    out[size - 1] = 0;
}

#define MOUSE_TYPE (DI8DEVTYPE_MOUSE | (DI8DEVTYPEMOUSE_UNKNOWN << 8)) // what Windows says of its own

template <typename DevInst> static void fill_instance(DevInst *d)
{
    DWORD size = d->dwSize;
    memset(d, 0, size);
    d->dwSize = size;
    d->guidInstance = GUID_SysMouse;
    d->guidProduct = GUID_SysMouse;
    d->dwDevType = MOUSE_TYPE;
    copy_name(d->tszInstanceName, MAX_PATH, "Mouse");
    copy_name(d->tszProductName, MAX_PATH, "Mouse");
}

void wl_vmouse_instance(DIDEVICEINSTANCEA *out)
{
    out->dwSize = sizeof *out;
    fill_instance(out);
}
void wl_vmouse_instance_w(DIDEVICEINSTANCEW *out)
{
    out->dwSize = sizeof *out;
    fill_instance(out);
}

// The mouse's objects, numbered and placed as in DIMOUSESTATE2: X, Y, Z (the wheel), the buttons
static const struct
{
    const GUID *guid;
    DWORD offset, type;
    const char *name;
} g_objects[] = {
    {&GUID_XAxis, DIMOFS_X, DIDFT_RELAXIS | DIDFT_MAKEINSTANCE(0), "X-axis"},
    {&GUID_YAxis, DIMOFS_Y, DIDFT_RELAXIS | DIDFT_MAKEINSTANCE(1), "Y-axis"},
    {&GUID_ZAxis, DIMOFS_Z, DIDFT_RELAXIS | DIDFT_MAKEINSTANCE(2), "Wheel"},
    {&GUID_Button, DIMOFS_BUTTON0, DIDFT_PSHBUTTON | DIDFT_MAKEINSTANCE(3), "Button 0"},
    {&GUID_Button, DIMOFS_BUTTON1, DIDFT_PSHBUTTON | DIDFT_MAKEINSTANCE(4), "Button 1"},
    {&GUID_Button, DIMOFS_BUTTON2, DIDFT_PSHBUTTON | DIDFT_MAKEINSTANCE(5), "Button 2"},
    {&GUID_Button, DIMOFS_BUTTON3, DIDFT_PSHBUTTON | DIDFT_MAKEINSTANCE(6), "Button 3"},
    {&GUID_Button, DIMOFS_BUTTON4, DIDFT_PSHBUTTON | DIDFT_MAKEINSTANCE(7), "Button 4"},
};
#define MOUSE_AXES 3
#define MOUSE_OBJECTS ((int)(sizeof g_objects / sizeof g_objects[0]))

// The object a property or an information is asked for, -1 when there is none
static int find_object(DWORD obj, DWORD how)
{
    for (int i = 0; i < MOUSE_OBJECTS; i++)
        if (how == DIPH_BYOFFSET ? g_objects[i].offset == obj
                                 : how == DIPH_BYID && DIDFT_GETINSTANCE(g_objects[i].type) == DIDFT_GETINSTANCE(obj) &&
                                       (DIDFT_GETTYPE(g_objects[i].type) & DIDFT_GETTYPE(obj)))
            return i;
    return -1;
}

template <typename ObjInst> static void fill_object(int i, ObjInst *o)
{
    DWORD size = o->dwSize;
    memset(o, 0, size);
    o->dwSize = size;
    o->guidType = *g_objects[i].guid;
    o->dwOfs = g_objects[i].offset;
    o->dwType = g_objects[i].type;
    o->dwFlags = i < MOUSE_AXES ? DIDOI_ASPECTPOSITION : 0;
    copy_name(o->tszName, MAX_PATH, g_objects[i].name);
}

template <typename Base, typename ObjCb, typename ObjInst, typename DevInst, typename EffCb, typename EffInfo, typename Str, typename ActFmt,
          typename ImgHdr>
class NullMouse : public Base
{
    LONG m_refs = 1;
    const IID &m_iid;
    DWORD m_buffer = 0, m_axisMode = DIPROPAXISMODE_ABS; // what the game set, told back to it

  public:
    explicit NullMouse(const IID &iid) : m_iid(iid)
    {
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, LPVOID *out) override
    {
        if (!out)
            return E_POINTER;
        if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, m_iid))
        {
            *out = this;
            AddRef();
            return S_OK;
        }
        *out = NULL;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override
    {
        return (ULONG)InterlockedIncrement(&m_refs);
    }
    ULONG STDMETHODCALLTYPE Release() override
    {
        LONG n = InterlockedDecrement(&m_refs);
        if (!n)
            delete this;
        return (ULONG)n;
    }
    HRESULT STDMETHODCALLTYPE GetCapabilities(LPDIDEVCAPS caps) override
    {
        if (!caps || caps->dwSize < sizeof(DIDEVCAPS_DX3))
            return DIERR_INVALIDPARAM;
        DWORD size = caps->dwSize;
        memset(caps, 0, size);
        caps->dwSize = size;
        caps->dwFlags = DIDC_ATTACHED | DIDC_EMULATED;
        caps->dwDevType = MOUSE_TYPE;
        caps->dwAxes = MOUSE_AXES;
        caps->dwButtons = MOUSE_OBJECTS - MOUSE_AXES;
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE EnumObjects(ObjCb cb, LPVOID ref, DWORD flags) override
    {
        if (!cb)
            return DIERR_INVALIDPARAM;
        for (int i = 0; i < MOUSE_OBJECTS; i++)
        {
            if (flags != DIDFT_ALL && !(DIDFT_GETTYPE(flags) & DIDFT_GETTYPE(g_objects[i].type)))
                continue;
            ObjInst o;
            o.dwSize = sizeof o;
            fill_object(i, &o);
            if (cb(&o, ref) == DIENUM_STOP)
                break;
        }
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE GetProperty(REFGUID prop, LPDIPROPHEADER h) override
    {
        if (!h)
            return DIERR_INVALIDPARAM;
        if (&prop == &DIPROP_BUFFERSIZE || &prop == &DIPROP_AXISMODE || &prop == &DIPROP_FFGAIN)
        {
            ((LPDIPROPDWORD)h)->dwData = &prop == &DIPROP_BUFFERSIZE ? m_buffer : &prop == &DIPROP_AXISMODE ? m_axisMode : DI_FFNOMINALMAX;
            return DI_OK;
        }
        if ((&prop == &DIPROP_GRANULARITY || &prop == &DIPROP_RANGE) && h->dwHow != DIPH_DEVICE)
        {
            int i = find_object(h->dwObj, h->dwHow);
            if (i < 0)
                return DIERR_OBJECTNOTFOUND;
            if (i >= MOUSE_AXES)
                return DIERR_UNSUPPORTED;
            if (&prop == &DIPROP_RANGE)
            {
                ((LPDIPROPRANGE)h)->lMin = DIPROPRANGE_NOMIN;
                ((LPDIPROPRANGE)h)->lMax = DIPROPRANGE_NOMAX;
            }
            else
                ((LPDIPROPDWORD)h)->dwData = g_objects[i].offset == DIMOFS_Z ? WHEEL_DELTA : 1;
            return DI_OK;
        }
        return DIERR_UNSUPPORTED;
    }
    HRESULT STDMETHODCALLTYPE SetProperty(REFGUID prop, LPCDIPROPHEADER h) override
    {
        if (!h)
            return DIERR_INVALIDPARAM;
        if (&prop == &DIPROP_BUFFERSIZE)
            m_buffer = ((LPCDIPROPDWORD)h)->dwData;
        else if (&prop == &DIPROP_AXISMODE)
            m_axisMode = ((LPCDIPROPDWORD)h)->dwData;
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE Acquire() override
    {
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE Unacquire() override
    {
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE GetDeviceState(DWORD size, LPVOID data) override
    {
        if (!data)
            return DIERR_INVALIDPARAM;
        memset(data, 0, size);
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE GetDeviceData(DWORD, LPDIDEVICEOBJECTDATA, LPDWORD count, DWORD) override
    {
        if (count)
            *count = 0;
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE SetDataFormat(LPCDIDATAFORMAT format) override
    {
        return format ? DI_OK : DIERR_INVALIDPARAM;
    }
    HRESULT STDMETHODCALLTYPE SetEventNotification(HANDLE) override
    {
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE SetCooperativeLevel(HWND, DWORD) override
    {
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE GetObjectInfo(ObjInst *o, DWORD obj, DWORD how) override
    {
        if (!o || (o->dwSize != sizeof *o && o->dwSize != FIELD_OFFSET(ObjInst, dwFFMaxForce)))
            return DIERR_INVALIDPARAM;
        int i = find_object(obj, how);
        if (i < 0)
            return DIERR_OBJECTNOTFOUND;
        fill_object(i, o);
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE GetDeviceInfo(DevInst *d) override
    {
        if (!d || (d->dwSize != sizeof *d && d->dwSize != FIELD_OFFSET(DevInst, guidFFDriver)))
            return DIERR_INVALIDPARAM;
        fill_instance(d);
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE RunControlPanel(HWND, DWORD) override
    {
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE Initialize(HINSTANCE, DWORD, REFGUID) override
    {
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE CreateEffect(REFGUID, LPCDIEFFECT, LPDIRECTINPUTEFFECT *out, LPUNKNOWN) override
    {
        if (out)
            *out = NULL;
        return DIERR_UNSUPPORTED;
    }
    HRESULT STDMETHODCALLTYPE EnumEffects(EffCb, LPVOID, DWORD) override
    {
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE GetEffectInfo(EffInfo *, REFGUID) override
    {
        return DIERR_DEVICENOTREG;
    }
    HRESULT STDMETHODCALLTYPE GetForceFeedbackState(LPDWORD) override
    {
        return DIERR_UNSUPPORTED;
    }
    HRESULT STDMETHODCALLTYPE SendForceFeedbackCommand(DWORD) override
    {
        return DIERR_UNSUPPORTED;
    }
    HRESULT STDMETHODCALLTYPE EnumCreatedEffectObjects(LPDIENUMCREATEDEFFECTOBJECTSCALLBACK, LPVOID, DWORD) override
    {
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE Escape(LPDIEFFESCAPE) override
    {
        return DIERR_UNSUPPORTED;
    }
    HRESULT STDMETHODCALLTYPE Poll() override
    {
        return DI_NOEFFECT;
    }
    HRESULT STDMETHODCALLTYPE SendDeviceData(DWORD, LPCDIDEVICEOBJECTDATA, LPDWORD count, DWORD) override
    {
        if (count)
            *count = 0;
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE EnumEffectsInFile(Str, LPDIENUMEFFECTSINFILECALLBACK, LPVOID, DWORD) override
    {
        return DIERR_UNSUPPORTED;
    }
    HRESULT STDMETHODCALLTYPE WriteEffectToFile(Str, DWORD, LPDIFILEEFFECT, DWORD) override
    {
        return DIERR_UNSUPPORTED;
    }
    HRESULT STDMETHODCALLTYPE BuildActionMap(ActFmt *, Str, DWORD) override
    {
        return DIERR_UNSUPPORTED;
    }
    HRESULT STDMETHODCALLTYPE SetActionMap(ActFmt *, Str, DWORD) override
    {
        return DIERR_UNSUPPORTED;
    }
    HRESULT STDMETHODCALLTYPE GetImageInfo(ImgHdr *) override
    {
        return DIERR_UNSUPPORTED;
    }
};

typedef NullMouse<IDirectInputDevice8A, LPDIENUMDEVICEOBJECTSCALLBACKA, DIDEVICEOBJECTINSTANCEA, DIDEVICEINSTANCEA, LPDIENUMEFFECTSCALLBACKA,
                  DIEFFECTINFOA, LPCSTR, DIACTIONFORMATA, DIDEVICEIMAGEINFOHEADERA>
    NullMouseA;
typedef NullMouse<IDirectInputDevice8W, LPDIENUMDEVICEOBJECTSCALLBACKW, DIDEVICEOBJECTINSTANCEW, DIDEVICEINSTANCEW, LPDIENUMEFFECTSCALLBACKW,
                  DIEFFECTINFOW, LPCWSTR, DIACTIONFORMATW, DIDEVICEIMAGEINFOHEADERW>
    NullMouseW;

void *wl_vmouse_create(int unicode)
{
    if (unicode)
        return static_cast<IDirectInputDevice8W *>(new (std::nothrow) NullMouseW(IID_IDirectInputDevice8W));
    return static_cast<IDirectInputDevice8A *>(new (std::nothrow) NullMouseA(IID_IDirectInputDevice8A));
}
