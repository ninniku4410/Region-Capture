# Region Capture · v1.0.0

[English](README.md) | [日本語](docs/README_ja-JP.md) | [한국어](docs/README_ko-KR.md) | [简体中文](docs/README_zh-CN.md) | [繁體中文](docs/README_zh-TW.md) | [Español](docs/README_es-ES.md) | [Português (Brasil)](docs/README_pt-BR.md) | [Русский](docs/README_ru-RU.md) | [Deutsch](docs/README_de-DE.md) | [Français](docs/README_fr-FR.md) | [Polski](docs/README_pl-PL.md) | [Türkçe](docs/README_tr-TR.md) | [Bahasa Indonesia](docs/README_id-ID.md) | [Italiano](docs/README_it-IT.md) | [Tiếng Việt](docs/README_vi-VN.md)

**Select part of a window once. Keep capturing that region when the window moves.**

Region Capture is a free, open-source, unofficial plugin for **OBS Studio** on Windows. Drag over a visible window to identify its target and capture only a rectangular region of its client area. It does **not** fall back to desktop capture if the target disappears.

**Developer-tested environment:** Windows 10 x64 with OBS Studio 32.0.4. Windows 11 and other OBS versions have not been verified.

## Features

- **One-drag automatic window detection**, with no manual target dropdown. Source name and controls follow the OBS interface language (15 languages, English fallback).
- **Window-following crop**: the chosen pixel region follows the original window as it moves; the crop is not proportionally resized if the window dimensions change.
- **Automatic canvas fit**: oversized captures and standby images are scaled down to the OBS base canvas without stretching or enlarging smaller content. On confirmation, plain unlocked scene items may have their position and scale adjusted to fit; custom bounds, rotations, locked items and groups remain under OBS control; existing crop values are retained.
- **Clear selection**: forget the target and saved crop, retaining the standby-image settings.
- **Selection controls**: a visible instruction panel, muted gray/amber selection colors changing to pale green after dragging, Confirm/Cancel, Esc and right-click cancellation.
- **Local standby image**: select a local image file. It appears before selection or after the target window closes, not during temporary capture interruptions. Image and capture transforms are saved separately.
- **Privacy-conscious target handling**: strict identity checks suppress capture on mismatch or loss. A configured standby image appears only when no target is selected or the original window closes.
- **Some games** may work by reusing an explicitly targeted, already-hooked OBS Game Capture source. Fullscreen games are not guaranteed to work.

## Install (Windows x64)

### Installer (when available)

1. Exit OBS Studio completely.
2. Download `Region_Capture_Setup_v1.0.0.exe` from **Releases**. Do not use installers for earlier builds.
3. Run the installer (administrator permissions may be required), then restart OBS.
4. Add **Region Capture** (translated name may vary) using the **+** in OBS Sources.

### Manual ZIP

1. Exit OBS Studio completely.
2. Download `Region_Capture_Manual_v1.0.0.zip` from **Releases**.
3. Unzip it and copy the included `obs-region-capture` folder to `C:\ProgramData\obs-studio\plugins\`.
4. Confirm that the DLL is located at `C:\ProgramData\obs-studio\plugins\obs-region-capture\bin\64bit\obs-region-capture.dll` and that `data\locale` contains 15 `.ini` files.
5. Restart OBS and select **Region Capture** in the Sources + menu.

Portable OBS installations may use a different plugin folder. Do not rename the internal DLL, folder, or source ID (`obs-region-capture`). The Microsoft Visual C++ runtime may be required.

## How to use

1. Add the Region Capture source; open **Properties**.
2. Click **Drag on Screen to Select Region**.
3. Drag a rectangle over the window you wish to capture; confirm using the green check. Cancel using the on-screen button, red X, right-click, or Esc.
4. To reset the target, click **Clear capture selection**. The plugin retains your standby image selection.

### Optional standby image

1. In **Standby Image File**, browse to a local image such as PNG or JPEG. OBS Image sources are not required.
2. Adjust the image position and size directly in the OBS canvas. Oversized images are automatically reduced to fit the base canvas.
3. The image layout is restored after clearing the selection or closing the target window. Minimization, title mismatch and temporary capture interruptions show transparency instead.
4. Click **Clear standby image** to unset the file without deleting it from your PC.

When selecting a new target, standby rendering is suppressed during the selection overlay to avoid a transient image flash. The **Clear capture selection** button and the main selection button are on separate rows in the standard OBS properties UI.

## Important limitations / privacy

- **No desktop-region capture mode** is implemented. A missing target never triggers automatic display-capture fallback.
- Other OBS sources, such as **Display Capture**, can still show private desktop content independently of this plugin.
- Exact window title and identity checking can stop output when a browser title changes. Window minimization and some protected/fullscreen game windows may not work.
- The pixel crop follows the window position; resizing the target window does not proportionally resize the selected rectangle.
- Test in a **local recording** before live streaming. Check target closure, standby transitions, and that nothing else in your scene shows the desktop.
- Image-format compatibility depends on OBS and your system. PNG and JPEG are sensible starting points.
- No real-time support, warranty, or guaranteed compatibility is provided. Report issues with **OBS version, Windows version, reproduction steps, and relevant OBS log excerpts**; remove personal data before sharing logs.

## Language support

UI languages: Japanese, English, Korean, Simplified Chinese, Traditional Chinese, Spanish, Brazilian Portuguese, Russian, German, French, Polish, Turkish, Indonesian, Italian, and Vietnamese. Restart OBS after changing its interface language. Documentation translations are included under [`docs/`](docs/) and welcome native-speaker review.

## Source, license, and acknowledgments

Source code is supplied alongside the binary packages. The distribution includes the complete corresponding source and a copy of the **GNU GPL version 2** license; see [`LICENSE`](LICENSE) for license terms. 

This is an independent, unofficial third-party plugin; it is **not affiliated with or endorsed by the OBS Project**.

The project is fully free regardless of tips or sponsorships. For optional support information, see [Support the project](SUPPORT.md). No features, updates, or priority support are restricted to donors. AI-assisted development and documentation were reviewed and tested by the developer.

## Optional tips and sponsorships

Tips are entirely optional. To support maintenance and future development, see [SUPPORT.md](SUPPORT.md). The plugin remains free and fully functional for everyone.

## Build / distribution

This source requires a Windows build against the compatible OBS libobs SDK. Use `scripts/Build-Windows.ps1` with the compatible libobs SDK and `scripts/Install-Windows.ps1` or the release packages for installation. Do not use `cmake --install` for deployment: its existing install layout does not match the standard OBS plugin directory structure. For GitHub packaging, follow the instructions in the separate Release Kit, and build the manual ZIP/installer using the **latest verified DLL**, not any earlier executable.
