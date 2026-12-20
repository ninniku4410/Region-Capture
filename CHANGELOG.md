# Changelog

## v1.0.1

- **Preview within Properties:** by default, finish a drag selection with ✓ or Enter and review the live candidate in the existing Region Capture Properties preview. No separate confirmation window. Until the Properties OK is pressed, the candidate is not sent to the source's output; Cancel discards the uncommitted selection. The existing capture or standby output continues while reviewing.
- **Immediate application:** added a per-source **Apply capture region immediately** checkbox, off by default. When enabled, confirming a valid region applies it and closes Properties through OBS's normal OK action. Canceled or invalid selections do not close the dialog.
- **Properties appearance:** lighter charcoal-gray background, clear settings heading and preview border distinguish this dialog from the live canvas. Other OBS source dialogs retain their theme. Candidate coordinates and the unapplied-status label are shown while reviewing.
- **Automatic capture method:** prefer WGC when OBS reports WGC is available for the private window capture; otherwise use OBS Automatic. Explicit BitBlt and WGC settings are unchanged. This reduces some black-capture cases but cannot detect all capture failures.
- **Browser tab detachment:** if the selected original window changes its verified title/class, show the configured standby image or transparency, without automatically choosing a newly detached window. Capture can resume when the original identity returns, or the user can select again.
- **Localization and packaging:** updated all 15 interface languages and usage documentation. Qt 6 Widgets from the matching OBS development SDK is required to build; OBS supplies the runtime. Retained the same plugin ID, installation location and installer AppId for in-place updates.
- **Build fix:** explicitly convert the preview window handle to HWND for GetClientRect.

## v1.0.0 (first public release)

- Automatic window recognition and window-following region capture.
- Automatic downscaling of oversized captures and standby images to the OBS base canvas, preserving aspect ratio; no new setting.
- Separate saved scene-item layouts for capture and standby images.
- Standby image shown before selection, after clearing, or when the target window closes; temporary interruptions remain transparent.
- 15 interface languages and documentation, local image selection, clear selection, and no desktop-capture fallback.
- Privacy: a window that cannot be told apart from another window with the same title, class and executable is refused at selection, and output becomes transparent while such a duplicate exists (OBS capture cannot be pinned to one window handle). The selection error explains how to make the window capturable, and a localized warning appears at the top of the source properties while output is hidden.
- Reliability: Region Capture's own capture now matches the window by executable and exact title (OBS executable priority), so a launcher or another program with the same window title is never hooked instead of the selected window. Duplicate detection follows OBS's actual matching rule.
- Privacy: hidden (cloaked) windows, such as windows on other virtual desktops, are ignored when selecting.
- Performance: only the selected region is rendered each frame instead of the whole target window, reducing GPU load when a small region of a large window is captured.
- Performance: the region selector keeps one drawing surface and updates only the changed area while dragging, instead of rebuilding a full-screen image on every mouse move.
- Selector: the OK/Cancel icons and the instruction panel always stay on the visible part of a real monitor (taskbar excluded); for a full-screen selection the icons move inside the box's top-right corner. The hint now mentions that Enter confirms.
- Capture method setting (Automatic / BitBlt / WGC) for Region Capture's own window capture, so games that appear black with BitBlt can use Windows Graphics Capture. Existing Window/Game Capture sources that are reused are never changed by this setting.
- Standby image is now also shown while the selected window is minimized; capture resumes when it is restored.
- Release packaging: the installer script (`installer.iss`) and the release build script are included in the source; all three packages are built from the same DLL.

Known limitations: developer-tested on Windows 10 x64 / OBS 32.0.4; other configurations unverified. No desktop-region mode. Crop coordinates do not resize proportionally with the target window.
