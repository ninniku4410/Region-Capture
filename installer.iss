; Region Capture - Inno Setup script for Region_Capture_Setup_v1.0.0.exe
; Copyright (C) 2026 ninniku4410
; SPDX-License-Identifier: GPL-2.0-or-later
;
; Do not compile this file directly. Run scripts\Build-GitHub-Assets.ps1,
; which prepares the "payload" folder next to this file, then calls ISCC.exe
; (Inno Setup 6.5 or later) and writes all release assets to "publish".
[Setup]
AppId=OBS-Region-Capture-Plugin
AppName=Region Capture
AppVersion=1.0.0
AppVerName=Region Capture v1.0.0
AppPublisher=ninniku4410
AppCopyright=Copyright (C) 2026 ninniku4410
VersionInfoVersion=1.0.0
VersionInfoProductVersion=1.0.0
VersionInfoCompany=ninniku4410
VersionInfoCopyright=Copyright (C) 2026 ninniku4410
VersionInfoDescription=Region Capture Setup
UninstallDisplayName=Region Capture (OBS Plugin)
DefaultDirName={commonappdata}\obs-studio\plugins\obs-region-capture
DisableDirPage=yes
DisableProgramGroupPage=yes
PrivilegesRequired=admin
ArchitecturesAllowed=x64os
ArchitecturesInstallIn64BitMode=x64os
MinVersion=10.0
OutputDir=publish
OutputBaseFilename=Region_Capture_Setup_v1.0.0
Compression=lzma
SolidCompression=yes
WizardStyle=modern
CloseApplications=yes
RestartApplications=no
LicenseFile=payload\obs-region-capture\LICENSE

[Files]
Source: "payload\obs-region-capture\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs
