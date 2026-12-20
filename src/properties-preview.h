// Region Capture - OBS Studio plugin
// Copyright (C) 2026 ninniku4410
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <obs.h>
#include <QDialog>
#include <QPointer>
#include <QString>

// An uncommitted, private capture displayed INSIDE the original OBS Properties
// preview frame. No extra confirmation window and no live-source update until OK.
// Successful staging transfers the transaction to the dialog; failure transfers
// nothing. All functions/callbacks run on the UI thread.
struct PropertiesPreviewCallbacks {
    void *user = nullptr;
    bool (*commit)(void *) = nullptr;
    void (*dispose)(void *) = nullptr;
    void (*refresh)(void *, obs_source_t *) = nullptr;
};

bool stage_region_properties_preview(const QPointer<QDialog> &dialog,
                                     obs_source_t *preview, const QString &caption,
                                     PropertiesPreviewCallbacks callbacks);
void discard_region_properties_preview(const QPointer<QDialog> &dialog);
