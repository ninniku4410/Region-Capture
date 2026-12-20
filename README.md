# Region Capture · v1.0.1

[English](README.md) | [日本語](docs/README_ja-JP.md) | [한국어](docs/README_ko-KR.md) | [简体中文](docs/README_zh-CN.md) | [繁體中文](docs/README_zh-TW.md) | [Español](docs/README_es-ES.md) | [Português (Brasil)](docs/README_pt-BR.md) | [Русский](docs/README_ru-RU.md) | [Deutsch](docs/README_de-DE.md) | [Français](docs/README_fr-FR.md) | [Polski](docs/README_pl-PL.md) | [Türkçe](docs/README_tr-TR.md) | [Bahasa Indonesia](docs/README_id-ID.md) | [Italiano](docs/README_it-IT.md) | [Tiếng Việt](docs/README_vi-VN.md)

**Select part of a window once. Keep capturing that region when the window moves.**

Region Capture is a free, open-source, unofficial plugin for **OBS Studio** on Windows. Drag over a visible window to identify its target and capture only a rectangular region of its client area. It does **not** fall back to desktop capture if the target disappears.

**Developer-tested environment:** Windows 10 x64 with OBS Studio 32.0.4. Windows 11 and other OBS versions have not been verified.

## Features

- **One-drag automatic window detection**, with no manual target dropdown. Source name and controls follow the OBS interface language (15 languages, English fallback).
- **Window-following crop**: the chosen pixel region follows the original window as it moves; the crop is not proportionally resized if the window dimensions change.
- **Automatic canvas fit**: oversized captures and standby images are scaled down to the OBS base canvas without stretching or enlarging smaller content. On confirmation, plain unlocked scene items may have their position and scale adjusted to fit; custom bounds, rotations, locked items and groups remain under OBS control; existing crop values are retained.
- **Clear selection**: forget the target and saved crop, retaining the standby-image settings.
- **Selection controls**: a charcoal-gray instruction panel, with visible selection borders, a green check mark, and cancellation using the on-screen button, X, Esc or right-click.
- **Review before applying**: by default, the check mark returns to Properties and shows the candidate in its preview. Click the existing **OK** there to apply the selected region. Enable **Apply capture region immediately** to apply at the check mark instead; the option is saved separately for each source.
- **Local standby image**: select a local image file. It appears before selection, while the original target window is minimized, closes, or changes its title/class (for example, when a browser tab is detached). Temporary capture interruptions still remain transparent. Image and capture transforms are saved separately.
- **Privacy-conscious target handling**: strict identity checks suppress capture on mismatch or loss. If the original window's title/class changes, show the configured standby image (or transparency if none is set), never a different tab or window.
- **Some games** may work by reusing an explicitly targeted, already-hooked OBS Game Capture source. Fullscreen games are not guaranteed to work.

## Install (Windows x64)

### Installer (when available)

1. Exit OBS Studio completely.
2. Download `Region_Capture_Setup_v1.0.1.exe` from **Releases**. Do not use installers for earlier builds.
3. Run the installer (administrator permissions may be required), then restart OBS.
4. Add **Region Capture** (translated name may vary) using the **+** in OBS Sources.

### Manual ZIP

1. Exit OBS Studio completely.
2. Download `Region_Capture_Manual_v1.0.1.zip` from **Releases**.
3. Unzip it and copy the included `obs-region-capture` folder to `C:\ProgramData\obs-studio\plugins\`.
4. Confirm that the DLL is located at `C:\ProgramData\obs-studio\plugins\obs-region-capture\bin\64bit\obs-region-capture.dll` and that `data\locale` contains 15 `.ini` files.
5. Restart OBS and select **Region Capture** in the Sources + menu.

When updating a locally built copy, replace both the DLL and all 15 files in `obs-region-capture\data\locale\` with files from the same source package. Copying only the DLL leaves the new controls without their translated text. The supplied `Install-Windows.ps1` installs both.

Portable OBS installations may use a different plugin folder. Do not rename the internal DLL, folder, or source ID (`obs-region-capture`). The Microsoft Visual C++ runtime may be required.

**Requirements:** OBS Studio 32 or later (64-bit). Older OBS versions cannot load the plugin.

**SmartScreen:** The installer and DLL are not code-signed, so Windows SmartScreen may show a warning. Download only from the official GitHub **Releases** page and compare the SHA256 values in `SHA256SUMS.txt`.

### Uninstall

- **Installer version:** Exit OBS, then remove **Region Capture (OBS Plugin)** in Windows **Settings > Apps**.
- **Manual ZIP version:** Exit OBS, then delete `C:\ProgramData\obs-studio\plugins\obs-region-capture`.

Only the Region Capture folder is removed. OBS Studio itself, other plugins and your scene collections are not touched; Region Capture sources left in a scene simply stop working.

## How to use

1. Add the Region Capture source and open **Properties**.
2. Leave **Apply capture region immediately** unchecked to review each new selection, or check it for immediate application. It is off by default and saved separately for each source.
3. Click **Drag on Screen to Select Region**, then drag a rectangle over the target window. Use the green ✓ or Enter to finish the selection. The on-screen cancel button, X, right-click or Esc discards it.

| Setting | When the selected region takes effect |
| --- | --- |
| Unchecked (default) | The check mark returns to Properties. Review the new region in the preview at the top and click the existing **OK** to apply and close. Cancel, Esc or closing Properties discards the uncommitted region. |
| Checked | The check mark applies the region immediately and closes OBS Properties using its normal OK action. |

The selection overlay uses dark charcoal gray. No separate confirmation window is used. While reviewing, the existing capture or standby image continues as usual; the candidate preview is not sent to this source's output. The overlay also leaves the current selection in place. To reset the target, click **Clear capture selection**; standby-image settings are retained.

When immediate application is on, a successful selection applies the region and closes OBS Properties using its normal OK action. In review mode, Properties stays open with a marked, uncommitted candidate preview. Its normal OK validates and applies the selection, then saves and closes; Cancel discards it and restores the source settings from the opening of Properties. Region Capture’s Properties has a lighter charcoal background, a labeled header and a preview border. Other source dialogs keep the OBS theme. On an unfamiliar host UI, automatic closing may be skipped; use the normal OK button to retain changes. If the embedded preview cannot be shown safely, the candidate is not applied. While reviewing, the candidate coordinates appear above the preview instead of the live numeric crop fields, and Restore Defaults is temporarily disabled. Select again to replace the candidate, or Clear capture selection to discard it and clear the target. The capture method, cursor and standby options still behave normally and the candidate preview follows them. Outside review, the numeric crop fields behave as standard live OBS properties.

### Optional standby image

1. In **Standby Image File**, browse to a local image such as PNG or JPEG. OBS Image sources are not required.
2. Adjust the image position and size directly in the OBS canvas. Oversized images are automatically reduced to fit the base canvas.
3. The image layout is restored after clearing the selection, when the original window is minimized or closed, or when its title/class changes. Temporary capture interruptions and ambiguous same-title targets remain transparent.
4. Click **Clear standby image** to unset the file without deleting it from your PC.

When selecting or reviewing a new target, the existing capture and standby-image logic continue until the new selection is applied. The **Clear capture selection** button and the main selection button are on separate rows in the standard OBS properties UI.

## Important limitations / privacy

- **No desktop-region capture mode** is implemented. A missing target never triggers automatic display-capture fallback.
- Other OBS sources, such as **Display Capture**, can still show private desktop content independently of this plugin.
- Exact window title and identity checking can stop capture when a browser tab changes or is detached. A configured standby image replaces capture until the original identity returns; the plugin does not automatically follow the detached tab into a new window. Select the region again to capture that new window. Some protected/fullscreen games may not work.
- The pixel crop follows the window position; resizing the target window does not proportionally resize the selected rectangle.
- **Restart behavior:** If OBS alone restarts while the target window stays open, capture resumes. After the target application or Windows restarts, capture is not restored automatically (standby image or transparent output); select the region again. Another window is never captured in its place.
- **Same-named windows:** OBS finds windows by title, class and executable, not by a unique window handle. If another window with exactly the same title is open (for example two windows of the same app), Region Capture refuses the selection or outputs transparency until only one remains, so that the other window is never shown. While hidden, a warning with instructions appears at the top of the source's properties.
- **Hidden windows:** Windows on other virtual desktops and other hidden (cloaked) windows cannot be selected.
- **Capture method:** Automatic now prefers WGC whenever OBS reports it available; otherwise it keeps OBS Automatic (usually BitBlt). It does not analyze video pixels or reliably detect all black captures. Select BitBlt or WGC manually if needed. A yellow border may appear on some Windows versions while WGC is used. Existing Window/Game Capture sources retain their own settings.
- **Audio** is not captured. Add an OBS audio source (for example Application Audio Capture) separately.
- **Capture cursor** also changes the cursor setting of an existing Game/Window Capture source that Region Capture reuses. The change remains after Region Capture is removed.
- **Multiple monitors:** Region selection is unavailable when the rectangle enclosing all monitors exceeds 40 million pixels.
- Test in a **local recording** before live streaming. Check target closure, standby transitions, and that nothing else in your scene shows the desktop.
- Image-format compatibility depends on OBS and your system. PNG and JPEG are sensible starting points.
- No real-time support, warranty, or guaranteed compatibility is provided. Report issues with **OBS version, Windows version, reproduction steps, and relevant OBS log excerpts**; remove personal data before sharing logs.

## Language support

UI languages: Japanese, English, Korean, Simplified Chinese, Traditional Chinese, Spanish, Brazilian Portuguese, Russian, German, French, Polish, Turkish, Indonesian, Italian, and Vietnamese. Restart OBS after changing its interface language. Documentation translations are included under [`docs/`](docs/) and welcome native-speaker review.

## Source, license, and acknowledgments

Copyright (C) 2026 ninniku4410

Region Capture is free software, licensed under the **GNU General Public License version 2 or (at your option) any later version**; see [`LICENSE`](LICENSE). It is distributed WITHOUT ANY WARRANTY. Every release package includes the complete corresponding source, including the build and packaging scripts and the installer script (`installer.iss`).

Third-party components: the plugin links against OBS Studio's libobs (GPL-2.0-or-later), Qt 6 supplied with OBS and the Microsoft Visual C++ runtime (a system component). The installer is created with Inno Setup. No other third-party code or assets are included.

This is an independent, unofficial third-party plugin; it is **not affiliated with or endorsed by the OBS Project**.

The project is fully free regardless of tips or sponsorships. For optional support information, see [Support the project](SUPPORT.md). No features, updates, or priority support are restricted to donors. AI-assisted development and documentation were reviewed and tested by the developer.

## Optional tips and sponsorships

Tips are entirely optional. To support maintenance and future development, see [SUPPORT.md](SUPPORT.md). The plugin remains free and fully functional for everyone.

## Build / distribution

Requirements: Windows 10/11 x64, Visual Studio 2022 (C++ desktop workload), CMake 3.28 or later, the OBS Studio 32.0.4 plugin SDK (a folder containing `libobsConfig.cmake`), the matching Qt 6 Widgets development SDK from the OBS dependencies, and Inno Setup 6.5 or later for the installer. Qt DLLs are supplied by OBS at runtime; do not copy or replace them with plugin files.

1. Build the DLL:
   `powershell -NoProfile -ExecutionPolicy Bypass -File scripts\Build-Windows.ps1 -LibobsDir "C:\path\to\obs-plugintemplate\.deps\cmake"`
   `-LibobsDir` is the folder that contains `libobsConfig.cmake` (with the official OBS plugin template this is `.deps\cmake`). The script adds its parent folder and that folder's subfolders (w32-pthreads, SIMDe, ...) to `CMAKE_PREFIX_PATH` automatically. The DLL is written to `build\Release\obs-region-capture.dll`.
   The script also looks for the matching OBS Qt 6 SDK, normally `.deps\obs-deps-qt6-2025-08-23-x64\lib\cmake\Qt6` for OBS 32.0.4. Use `-Qt6Dir` to specify the directory containing `Qt6Config.cmake` if needed.
2. Create all release assets (manual ZIP, installer, source ZIP and `SHA256SUMS.txt`) in `publish\`:
   `powershell -NoProfile -ExecutionPolicy Bypass -File scripts\Build-GitHub-Assets.ps1`
   The script puts the same DLL, locale files and source ZIP into every package. `installer.iss` is compiled by this script; do not compile it directly.
3. For a local test installation without packaging, run `scripts\Install-Windows.ps1 -DllPath build\Release\obs-region-capture.dll` from an administrator PowerShell.

Do not use `cmake --install` for deployment: its install layout does not match the OBS plugin directory structure. The release test checklist is in [`TEST_PLAN_JA.md`](TEST_PLAN_JA.md) (Japanese).
