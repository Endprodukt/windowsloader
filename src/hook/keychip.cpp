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

// KEYCHIP (game.h): the cabinet's ALL.Net keychip, the one its online server gave it.
//
// The made-up keychip is the same on every PC: a server cannot tell two cabinets apart by it, and may
// refuse it. ALLS, Nu and RingEdge games ask windowsloader for theirs and present this one themselves
// (alls.cpp, ringedge.cpp, allnet.cpp). Mario Kart DX and Wangan Midnight check that their serial comes
// from their key, the Raw Thrills games and Battle Gear 4 have none: only windowsloader can tell the
// server which cabinet they run on, so that the server lets this PC's address in.
//   POST /sys/servlet/Keychip, "keychip=A69E01K0427&game=mkdx"
//   200: taken, or with the text UNKNOWN, not one the server gave but let in; 403: refused; 404: a server
//   without that page.
// Told again every 5 minutes: a home line's address may change. Never sent without a server set by the
// user: a keychip is what the server knows the cabinet by.

#include <winsock2.h>
#include <ws2tcpip.h>

#include <windows.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "hooks.h"
#include "log.h"
#include "settings.h"

#define KEYCHIP_AGAIN_MS (5 * 60 * 1000)
#define KEYCHIP_RETRY_MS (30 * 1000) // the server not reached
#define KEYCHIP_UNKNOWN 1            // keychip_send: 200, UNKNOWN

static char g_short[12], g_long[17];
static char g_host[WL_OPTION_VALUE_SIZE], g_port[16];

const char *wl_keychip_short(void)
{
    return g_short[0] ? g_short : NULL;
}

const char *wl_keychip_long(void)
{
    return g_long[0] ? g_long : NULL;
}

// The server in the option key ("host", "host:port"), its port in portKey's when it has one
static int server_from(const char *key, const char *portKey)
{
    char v[WL_OPTION_VALUE_SIZE], port[WL_OPTION_VALUE_SIZE] = "80";
    wl_game_option(key, v, sizeof v);
    if (portKey)
        wl_game_option(portKey, port, sizeof port);
    char *host = v + strspn(v, " \t");
    host[strcspn(host, " \t\r\n")] = 0;
    if (char *colon = strchr(host, ':'))
    {
        *colon = 0;
        snprintf(port, sizeof port, "%s", colon + 1);
    }
    if (!host[0])
        return 0;
    int n = atoi(port);
    snprintf(g_host, sizeof g_host, "%s", host);
    snprintf(g_port, sizeof g_port, "%d", n > 0 && n < 65536 ? n : 80);
    return 1;
}

// The game's online server. Battle Gear 4's NESYS_SERVER is left out: its default is not the user's
static int server_find(void)
{
    char v[WL_OPTION_VALUE_SIZE];
    wl_game_option("TITLE_SERVER", v, sizeof v);
    if (v[0])
        return !_stricmp(v, "ARTEMIS") && server_from("TITLE_HOST", "TITLE_PORT");
    return server_from("AUTH_SERVER", NULL) || server_from("ARCSERVER", NULL);
}

void wl_keychip_settings(void)
{
    char v[WL_OPTION_VALUE_SIZE], id[16];
    const char *where = wl_game_option_section();
    wl_settings_get(where, "KEYCHIP", "", v, sizeof v);
    if (!v[0])
    {
        where = "Network";
        wl_settings_get(where, "KEYCHIP", "", v, sizeof v);
    }
    if (!v[0])
        return;
    // Servers show it with or without its dash, and it is copied by hand
    int n = 0, bad = 0;
    for (const char *c = v; *c; c++)
    {
        if (*c == '-' || *c == ' ' || *c == '"')
            continue;
        if (!(*c >= '0' && *c <= '9') && !(*c >= 'A' && *c <= 'Z') && !(*c >= 'a' && *c <= 'z'))
            bad = 1;
        else if (n < 15)
            id[n++] = (char)(*c >= 'a' && *c <= 'z' ? *c - 32 : *c);
        else
            bad = 1;
    }
    if (bad || (n != 11 && n != 15))
    {
        wl_log("keychip: [%s] KEYCHIP = %s is not a keychip (11 letters and digits, A69E01K0427, or 16 with the dash, "
               "A69E-01K04270000): ignored, the game keeps its own",
               where, v);
        return;
    }
    if (!server_find())
    {
        // A game's companion (Initial D 6, 7 and 8's picodaemon) may have a section of its own, without the
        // game's server: said there, "not used" would be read as the game's
        if (!wl_game_companion_of())
            wl_log("keychip: [%s] KEYCHIP not used: this game has no online server set", where);
        return;
    }
    while (n < 15)
        id[n++] = '0'; // the servers show 11 characters only, the games want the 4 last too
    snprintf(g_short, sizeof g_short, "%.11s", id);
    snprintf(g_long, sizeof g_long, "%.4s-%.11s", id, id + 4);
    wl_log("keychip: [%s] KEYCHIP %s (%s)", where, g_short, g_long);
    // ALLS and Nu: amdaemon reads it there, and alls.cpp made that key before the settings were known
    if (wl_registry_set_value("SYSTEM\\SEGA\\SystemProperty\\keychip", "keychipId", REG_BINARY, g_long, 16))
        wl_log("keychip: the registry's keychipId is %s", g_long);
}

// The answer's status, 0 when the server is not reached
static int keychip_send(void)
{
    int status = 0;
    char body[96], request[768];
    int length = snprintf(body, sizeof body, "keychip=%s&game=%s", g_short, wl_game_option_section() + 5); // after "Game."
    int n = snprintf(request, sizeof request,
                     "POST /sys/servlet/Keychip HTTP/1.0\r\nHost: %s\r\nContent-Type: application/x-www-form-urlencoded\r\n"
                     "Content-Length: %d\r\nConnection: close\r\n\r\n%s",
                     g_host, length, body);
    if (length < 0 || length >= (int)sizeof body || n < 0 || n >= (int)sizeof request)
        return 0;
    wl_busy_enter(); // windowsloader's network rules are the game's: they would send this elsewhere
    struct addrinfo hints = {0}, *ai = NULL;
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    if (!getaddrinfo(g_host, g_port, &hints, &ai) && ai)
    {
        SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (s != INVALID_SOCKET)
        {
            DWORD timeout = 5000;
            setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout, sizeof timeout);
            setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, (const char *)&timeout, sizeof timeout);
            if (!connect(s, ai->ai_addr, (int)ai->ai_addrlen) && send(s, request, n, 0) == n)
            {
                char reply[1024];
                int got = 0, r;
                while (got < (int)sizeof reply - 1 && (r = recv(s, reply + got, (int)sizeof reply - 1 - got, 0)) > 0)
                    got += r;
                reply[got] = 0;
                if (sscanf_s(reply, "HTTP/%*d.%*d %d", &status) != 1)
                    status = 0;
                const char *text = strstr(reply, "\r\n\r\n");
                if (status == 200 && text && strstr(text, "UNKNOWN"))
                    status = KEYCHIP_UNKNOWN;
            }
            closesocket(s);
        }
        freeaddrinfo(ai);
    }
    wl_busy_leave();
    return status;
}

static DWORD WINAPI keychip_thread(LPVOID)
{
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa))
        return 0;
    for (int last = -1;;)
    {
        int status = keychip_send();
        if (status != last)
        {
            last = status;
            if (status == 200)
                wl_log("keychip: %s taken by %s:%s", g_short, g_host, g_port);
            else if (status == KEYCHIP_UNKNOWN)
                wl_log("keychip: %s is not one %s:%s gave; it lets this PC in for now", g_short, g_host, g_port);
            else if (status == 403)
                wl_log("keychip: %s REFUSED by %s:%s: not one it gave, or taken back", g_short, g_host, g_port);
            else if (status == 404)
                wl_log("keychip: %s:%s does not take keychips from windowsloader (HTTP 404): not asked again", g_host, g_port);
            else if (status)
                wl_log("keychip: HTTP %d from %s:%s", status, g_host, g_port);
            else
                wl_log("keychip: %s:%s not reached, tried again every %d s", g_host, g_port, KEYCHIP_RETRY_MS / 1000);
        }
        if (status == 404)
            return 0;
        Sleep(status ? KEYCHIP_AGAIN_MS : KEYCHIP_RETRY_MS);
    }
}

void wl_keychip_start(void)
{
    if (!g_short[0])
        return;
    if (HANDLE t = CreateThread(NULL, 0, keychip_thread, NULL, 0, NULL))
        CloseHandle(t);
}
