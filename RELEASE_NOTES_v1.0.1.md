# Region Capture v1.0.1

This maintenance update improves the capture selection workflow, the Properties interface and capture reliability.

## What's new

- Review a newly selected region directly in the existing Properties preview. No separate confirmation window.
- With **Apply capture region immediately** enabled, confirming a valid selection applies the region and closes Properties automatically.
- With that option disabled (the default), the new region is not sent to the source's output until you click **OK** in Properties. Cancel discards an uncommitted selection.
- Region Capture uses a lighter charcoal-gray Properties background, a labeled header and a preview border to help distinguish settings from the live canvas.
- Automatic capture now prefers WGC when available for the private Window Capture source. BitBlt and WGC can still be selected manually.
- When detaching a browser tab changes the original window's verified title/class, the configured standby image (or transparency) is shown instead of automatically capturing a different window. Select the new window again if needed.
- Updated all 15 interface languages and their documentation.

## Requirements and downloads

Windows 10/11 x64, OBS Studio 32 or later. Tested on Windows 10 x64 with OBS Studio 32.0.4; other configurations have not been verified.

| File | Description |
|---|---|
| `Region_Capture_Setup_v1.0.1.exe` | Installer (recommended for updating v1.0.0) |
| `Region_Capture_Manual_v1.0.1.zip` | Manual installation |
| `Region_Capture_Source_v1.0.1.zip` | Complete corresponding source code and build/installer scripts (GPL-2.0-or-later) |
| `SHA256SUMS.txt` | SHA256 checksums of the three distribution files |

Close OBS completely before installing or updating. The plugin ID and installation directory are unchanged. The installer and DLL are not code-signed, so Windows SmartScreen may show a warning. Obtain the files from this official project release and compare their hashes against `SHA256SUMS.txt`.

Region Capture never falls back to desktop capture. Always verify your scene and the selected region with a local recording before streaming. Other OBS sources are independent of this plugin.

---

## 日本語

範囲キャプチャの操作性とキャプチャの安定性を改善した修正版です。

- 別ウィンドウの確認画面を廃止し、プロパティ内でキャプチャ内容を確認できるようにしました。
- 「キャプチャ範囲を即座に反映」がオンの場合、✓で映像を反映し、プロパティも自動で閉じます。
- オフの場合（初期設定）は、プロパティのOKを押すまで新しいキャプチャ範囲が映像に反映されません。キャンセルで未確定の選択を破棄できます。
- プロパティの背景を明るめのチャコールグレーに変更し、見出しとプレビュー枠を追加しました。
- キャプチャ方式の「自動」が、利用可能な場合にWGCを優先するようになりました。BitBltとWGCの手動選択も引き続き使用できます。
- ブラウザのタブ切り離しなどで元のウィンドウのタイトル・クラスが変わった場合、待機画像（未設定なら透明）へ切り替わります。切り離された新しいウィンドウを勝手にキャプチャしません。必要に応じて範囲を選び直してください。
- 15言語の表示とREADMEを更新しました。

**動作環境：** Windows 10/11（64ビット）、OBS Studio 32以降。Windows 10 x64・OBS Studio 32.0.4で動作確認。他の構成は未検証です。

**更新方法：** OBSを完全に終了してから、新しいインストーラーを実行してください。v1.0.0と同じプラグインとして更新する設計です。手動版ZIPで更新する場合も、DLLと言語ファイルを同じ版で揃えてください。

電子署名がないためSmartScreenの警告が表示される場合があります。配布ページからダウンロードし、SHA256を照合してください。配信前にはローカル録画で映像を確認してください。

本プラグインはGPL-2.0-or-laterで公開される非公式のOBS Studio用プラグインです。
