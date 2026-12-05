# Region Capture v1.0.0: インストールと最終テスト

**このZIPはソースコードです。Windows用DLLやインストーラーは含みません。**
以前の正常動作版をバックアップしてから、新しいDLLを1回ビルドしてください。

## 配置

1. OBS Studioを終了します。
2. 既存の `C:\OBS-Dev\obs-region-capture` を `obs-region-capture-backup` へリネームしてバックアップします。
3. このZIPの `region-capture` フォルダの**中身すべて**を `C:\OBS-Dev\obs-region-capture` へコピーします。
4. `C:\OBS-Dev\obs-region-capture\CMakeLists.txt` と `src\` と `data\locale\` が見える状態にします。
5. 古い `build` フォルダは新しいソースへコピーしません。

## ビルド・導入

以前から使っているOBS 32.0.4対応SDKとビルドヘルパーがある場合、PowerShellで以下を実行します。

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File "C:\OBS-Dev\Build-OBS-Region-Capture-32.ps1"
```

エラーがないことと、`C:\OBS-Dev\obs-region-capture\build\Release\obs-region-capture.dll` の更新日時を確認します。

OBSが閉じている状態で、管理者権限のPowerShellから次のようにインストールできます。

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File "C:\OBS-Dev\obs-region-capture\scripts\Install-Windows.ps1" -DllPath "C:\OBS-Dev\obs-region-capture\build\Release\obs-region-capture.dll"
```

DLLと15個の言語INIの配置先は次のとおりです。

- `C:\ProgramData\obs-studio\plugins\obs-region-capture\bin\64bit\obs-region-capture.dll`
- `C:\ProgramData\obs-studio\plugins\obs-region-capture\data\locale\*.ini`

このプラグインは表示名のみ言語切り替えします。OBS内部のソースID/DLL名は従来の `obs-region-capture` のままです。

## 公開前の最終テスト（ローカル録画）

- OBS基本キャンバス1920×1080で4Kモニター上の大きい範囲を選択し、自動縮小を確認。
- 小さい範囲は拡大せず、縦長・横長の範囲も比率維持。
- 大きな待機画像の自動縮小、画像を移動・サイズ変更した後の配置保存。
- 範囲確定・解除・再選択・対象終了・OBS再起動後の画像配置復元。
- 最小化、タイトル不一致、一時中断では待機画像に切り替わらず透明。
- ウィンドウ追従、ゲーム、選択キャンセル、デスクトップ代替なし、境界ボックス・グループを確認。
- 日本語・英語UIと可能な限り全15言語を確認。
- インストーラー・手動ZIPの導入、上書き、アンインストール、SHA256照合。

動作確認環境：Windows 10 x64 / OBS Studio 32.0.4。他の構成は未検証。
