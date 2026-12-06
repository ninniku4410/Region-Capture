// Region Capture - OBS Studio plugin
// Copyright (C) 2026 ninniku4410
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <windows.h>
// The caller owns user until the selection finishes. The callbacks run on OBS UI thread.
using SelectorFinished = void (*)(void *user, bool accepted, RECT screen_rect);
using AutoSelectorFinished = void (*)(void *user, bool accepted, RECT selected_screen_rect,
                                      HWND selected_window, RECT client_screen_rect);
void selector_open(void *user, RECT existing_screen_rect, RECT allowed_screen_rect,
                   SelectorFinished finished, const wchar_t *instruction,
                   const wchar_t *ready, const wchar_t *cancel, const wchar_t *hint);
void selector_open_auto(void *user, AutoSelectorFinished finished,
                        const wchar_t *instruction, const wchar_t *ready,
                        const wchar_t *cancel, const wchar_t *hint);
