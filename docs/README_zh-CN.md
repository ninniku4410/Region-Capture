# Region Capture · v1.0.0

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture 是一款适用于 Windows 的免费 OBS Studio 插件。拖动鼠标选择屏幕区域后，插件会自动识别目标窗口，并在窗口移动时跟随所选区域。目标窗口消失后，不会自动切换为桌面捕获。

**开发者已验证：Windows 10 64 位、OBS Studio 32.0.4。其他版本尚未验证。**

## 主要功能

自动识别窗口、跟随移动并清除所选区域。过大的捕获区域和待机图片会按比例缩小至 OBS 基础画布内，不放大小尺寸内容。

## 安装 (Windows 64 位)

完全退出 OBS。在 Releases 中下载 `Region_Capture_Manual_v1.0.0.zip`，解压并将 `obs-region-capture` 文件夹复制到 `C:\ProgramData\obs-studio\plugins\`。确认 `bin\64bit\obs-region-capture.dll` 存在，且 `data\locale` 中有 15 个 `.ini` 文件，然后重启 OBS。如果提供安装程序，也可使用 `Region_Capture_Setup_v1.0.0.exe`。

**运行要求：** OBS Studio 32 或更高版本（64 位）。较旧的 OBS 无法加载此插件。

**SmartScreen：** 安装程序和 DLL 没有代码签名，Windows SmartScreen 可能会显示警告。请只从官方 GitHub Releases 下载，并核对 `SHA256SUMS.txt` 中的 SHA256 值。

**卸载：** 安装程序版请先退出 OBS，然后在 Windows“设置”>“应用”中卸载“Region Capture (OBS Plugin)”。手动 ZIP 版请先退出 OBS，然后删除 `C:\ProgramData\obs-studio\plugins\obs-region-capture` 文件夹。只会删除 Region Capture 文件夹，不影响 OBS 本体、其他插件和场景集合。

## 使用方法

在 OBS 的来源列表中添加 Region Capture，打开属性，点击“在屏幕上拖动以选择区域”，拖动选择范围并点击绿色对勾确认。可用 Esc、右键或取消按钮退出。点击“清除捕获区域选择”可重置目标窗口和裁剪坐标。

## 待机图片

选择本地 PNG/JPEG 文件。待机图片仅在尚未选择、清除选择、目标窗口最小化期间或目标窗口关闭时显示。临时捕获中断时输出透明。在 OBS 中调整图片大小和位置，与捕获画面分别保存。清除设置不会删除原文件。

## 注意事项

不支持桌面区域捕获。OBS 的其他“显示器采集”来源仍可能显示桌面。窗口标题变化、最小化或部分游戏可能导致捕获停止。窗口大小变化时，裁剪区域不会按比例调整。直播前请先使用本地录像测试。

- **重启后：** 目标窗口保持打开、仅重启 OBS 时会恢复捕获。目标程序或 Windows 重启后不会自动恢复（显示待机图片或透明），需要重新选择区域。不会改为显示其他窗口。
- **同名窗口：** OBS 通过标题、类名和可执行文件名（而不是唯一句柄）查找窗口。如果另有一个标题完全相同的窗口打开，插件会拒绝选择，或在只剩一个窗口之前输出透明画面。 隐藏期间，源属性窗口顶部会显示附有解决方法的警告。
- 无法选择位于其他虚拟桌面等未显示在屏幕上的窗口。
- **捕获方式：** 如果游戏等窗口显示为黑屏，请在源属性中将“捕获方式”设为 WGC。“自动”也会对浏览器（Chrome、Edge、Firefox）和 Office 使用 WGC。在某些 Windows 版本中，使用 WGC 时目标窗口周围可能显示黄色边框（Windows 的行为）。复用现有的窗口/游戏捕获源时，将使用该源自身的方式。
- **不捕获音频。** 如需音频，请另外添加 OBS 音频源（例如“应用程序音频捕获”）。
- **捕获光标** 设置也会更改 Region Capture 复用的现有游戏/窗口捕获源的光标设置，删除 Region Capture 后该更改仍会保留。
- 当包含所有显示器的矩形超过 4000 万像素时，无法选择区域。

## 许可证

本软件免费且开源，提供对应源码及 GNU GPL 第 2 版许可证文本。与 OBS Project 无官方隶属或认可关系。欢迎母语使用者审核翻译。

Copyright (C) 2026 ninniku4410。以 GNU GPL 第 2 版或（您可选择的）任何更高版本授权，不提供任何担保。所有发布包均包含完整的对应源代码，包括构建、打包脚本和安装程序脚本（`installer.iss`）。外部组件仅有 OBS Studio 的 libobs（GPL-2.0-or-later）和 Microsoft Visual C++ 运行库；安装程序使用 Inno Setup 制作。


## 支持开发

Region Capture 的所有功能始终免费，无需捐赠。如果您愿意支持开发，请查看[自愿赞助与打赏方式](../SUPPORT.md)。赞助不会解锁额外功能或提供优先支持。

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
