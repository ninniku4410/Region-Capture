// Region Capture - OBS Studio plugin
// Copyright (C) 2026 ninniku4410
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <QDialog>
#include <QPointer>

// OBS 32's native source-properties form is a Qt dialog. Use its public
// widget API, not private OBS frontend classes, HWND captions or key input.
// All these functions are UI-thread only (the theme scheduler safely ignores
// source-property queries from other threads).
void schedule_region_properties_theme();
QPointer<QDialog> active_region_properties_dialog(WId native_window);
bool accept_region_properties_dialog(const QPointer<QDialog> &dialog);
