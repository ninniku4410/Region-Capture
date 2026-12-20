# Security and privacy

Region Capture is not a desktop-capture tool. Its normal target is a selected window or a compatible specifically matched game capture. When the target becomes unavailable or its identity does not match, it suppresses captured content rather than switching to Display Capture. If a standby image is explicitly selected and no target is selected, the original window is minimized or closed, or its verified title/class changes, that chosen local image may appear. Without a standby file, these states are transparent. Temporary hook interruptions and ambiguous same-title windows remain transparent.

**Important:** Other OBS scene sources, including Display Capture, are independent and can still reveal your desktop. Always test using local recording before streaming. Strict title matching may stop capture on ordinary title changes. No security guarantee is implied.

When filing a bug or security report, include operating system/OBS versions and steps to reproduce. Scrub personal information, tokens, window titles, file paths and IP addresses from logs/screenshots. Do not submit private credentials.

No bug bounty or guaranteed response time is offered.
