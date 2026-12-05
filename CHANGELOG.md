# Changelog

## v1.0.0 (first public release)

- Automatic window recognition and window-following region capture.
- Automatic downscaling of oversized captures and standby images to the OBS base canvas, preserving aspect ratio; no new setting.
- Separate saved scene-item layouts for capture and standby images.
- Standby image shown before selection, after clearing, or when the target window closes; temporary interruptions remain transparent.
- 15 interface languages and documentation, local image selection, clear selection, and no desktop-capture fallback.
- Same functional implementation as the developer-tested final release candidate; version metadata updated for public release.

Known limitations: developer-tested on Windows 10 x64 / OBS 32.0.4; other configurations unverified. No desktop-region mode. Crop coordinates do not resize proportionally with the target window.
