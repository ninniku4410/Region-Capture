# Region Capture · v1.0.1

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture 是適用於 Windows 的免費 OBS Studio 外掛。拖曳選取畫面範圍後，外掛會自動辨識目標視窗，並在視窗移動時追蹤選取範圍。目標視窗消失時，不會自動改為擷取桌面。

**開發者已測試：Windows 10 64 位元、OBS Studio 32.0.4。其他環境尚未驗證。**

## 主要功能

自動辨識視窗、追蹤移動並清除選取範圍。過大的擷取區域及待機圖片會依比例縮小至 OBS 基礎畫布內，不放大小尺寸內容。

## 安裝 (Windows 64 位元)

完全關閉 OBS。從 Releases 下載 `Region_Capture_Manual_v1.0.1.zip`，解壓縮後將 `obs-region-capture` 資料夾複製到 `C:\ProgramData\obs-studio\plugins\`。確認 `bin\64bit\obs-region-capture.dll` 與 `data\locale` 中的 15 個 `.ini` 檔案存在，接著重新啟動 OBS。若有提供安裝程式，也可使用 `Region_Capture_Setup_v1.0.1.exe`。

更新自行編譯的版本時，請將 DLL 和 `obs-region-capture\data\locale\` 中的 15 個語言檔案一併換成同一原始碼套件中的檔案。只換 DLL 會缺少新控制項的翻譯。隨附的 `Install-Windows.ps1` 會安裝兩者。

**執行需求：** OBS Studio 32 或更新版本（64 位元）。較舊的 OBS 無法載入此外掛。

**SmartScreen：** 安裝程式和 DLL 沒有程式碼簽章，Windows SmartScreen 可能會顯示警告。請只從官方 GitHub Releases 下載，並核對 `SHA256SUMS.txt` 中的 SHA256 值。

**解除安裝：** 安裝程式版請先結束 OBS，再於 Windows「設定」>「應用程式」中解除安裝「Region Capture (OBS Plugin)」。手動 ZIP 版請先結束 OBS，再刪除 `C:\ProgramData\obs-studio\plugins\obs-region-capture` 資料夾。只會刪除 Region Capture 資料夾，不影響 OBS 本體、其他外掛與場景集合。

## 使用方式

在 OBS 的來源清單新增 Region Capture，開啟屬性，按下**在畫面上拖曳以選取區域**，然後在目標視窗上拖曳選取範圍。按綠色 ✓ 或 Enter 完成選取；取消按鈕、×、滑鼠右鍵或 Esc 可放棄此次選取。

**立即套用擷取範圍**決定新範圍何時生效。

- **關閉（預設）：** 按下 ✓ 後回到屬性視窗。檢視上方預覽中的新範圍，按該視窗的 **OK** 套用。取消、Esc 或關閉屬性視窗會放棄尚未套用的候選範圍。
- **開啟：** 按下 ✓ 後立即套用，並透過 OBS 的正常 OK 操作關閉屬性視窗。

此設定依來源儲存。Region Capture 的屬性使用炭灰色背景、標題和預覽邊框，其他來源維持 OBS 佈景主題。套用前，候選範圍只顯示於屬性視窗內，不會出現在此來源的輸出中。不再使用獨立的確認視窗。

確認期間，候選座標顯示在預覽上方，原有數字座標欄位隱藏，預設值按鈕暫時停用。再次拖曳可取代候選範圍。擷取方式、游標和待機圖片仍可照常修改，預覽也會更新。**取消**會放棄候選範圍並恢復開啟屬性時的設定。**清除擷取範圍選取**會放棄候選範圍，重設目標和座標，保留待機圖片。沒有候選範圍時，數字座標欄位仍直接生效。

## 待機圖片

選擇本機 PNG/JPEG 檔案。待機圖片會在未選取、清除選取、原視窗最小化或關閉時，或原視窗標題／類別名稱改變時（例如將瀏覽器分頁分離成新視窗）顯示。暫時擷取中斷時輸出透明。在 OBS 中調整圖片大小及位置，與擷取畫面分開儲存。清除設定不會刪除原始檔案。

## 注意事項

目前不支援桌面區域擷取。OBS 的其他顯示器擷取來源仍可能顯示桌面。視窗標題變更、最小化或部分遊戲可能使擷取停止。視窗尺寸改變時，裁切範圍不會依比例縮放。直播前請先進行本機錄影測試。

- **重新啟動後：** 目標視窗維持開啟、僅重新啟動 OBS 時會恢復擷取。目標程式或 Windows 重新啟動後不會自動恢復（顯示待機圖片或透明），需要重新選取範圍。不會改為顯示其他視窗。
- **同名視窗：** OBS 以標題、類別與執行檔名稱（而非唯一控制代碼）尋找視窗。若另有一個標題完全相同的視窗開啟，外掛會拒絕選取，或在只剩一個視窗之前輸出透明畫面。 隱藏期間，來源內容視窗頂端會顯示附有解決方法的警告。
- 無法選取位於其他虛擬桌面等未顯示在畫面上的視窗。
- **擷取方式：**「自動」模式在 OBS 支援 WGC 時會優先使用 WGC；否則保留 OBS 原本的自動選擇（通常為 BitBlt）。無法可靠地將黑色畫面判定為擷取失敗。如有問題，請手動選擇 BitBlt 或 WGC。部分 Windows 版本使用 WGC 時會出現黃色邊框。重複使用現有視窗／遊戲擷取來源時，會保留該來源本身的設定。
- **不擷取音訊。** 如需音訊，請另外加入 OBS 音訊來源（例如「應用程式音訊擷取」）。
- **擷取游標** 設定也會變更 Region Capture 重複使用的現有遊戲/視窗擷取來源的游標設定，刪除 Region Capture 後該變更仍會保留。
- 當包含所有螢幕的矩形超過 4000 萬像素時，無法選取範圍。

## 授權

免費開放原始碼，附有對應原始碼與 GNU GPL 第 2 版授權條款。並非 OBS Project 的官方產品。歡迎母語使用者協助校對翻譯。

Copyright (C) 2026 ninniku4410。以 GNU GPL 第 2 版或（您可選擇的）任何更新版本授權，不提供任何擔保。所有發佈套件皆包含完整的對應原始碼，包括建置、封裝指令碼與安裝程式指令碼（`installer.iss`）。外部元件僅有 OBS Studio 的 libobs（GPL-2.0-or-later）、OBS 隨附的 Qt 6與 Microsoft Visual C++ 執行階段；安裝程式以 Inno Setup 製作。


## 支持開發

Region Capture 的所有功能始終免費，不需要捐款。如果您願意支持開發，請參閱[自願贊助與小額支持方式](../SUPPORT.md)。贊助不會解鎖額外功能或提供優先支援。

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
