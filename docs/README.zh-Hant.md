# Silver Palace Mac 啟動器（非官方，實驗性）

[English](../README.md) · [한국어](README.ko.md) · [日本語](README.ja.md) · [简体中文](README.zh-Hans.md) · **繁體中文** · [ไทย](README.th.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Español](README.es.md) · [Русский](README.ru.md) · [Português (Brasil)](README.pt-BR.md) · [Bahasa Indonesia](README.id.md)

提問和解決問題：歡迎加入 [Discord 社群](https://discord.gg/y9mxJv2ctT)。

這是在 Apple 晶片 Mac 上以 Wine 和 D3DMetal（Apple GPTK）執行 Silver Palace PC 版的啟動器。
本專案為非官方專案，與 Elementa Games、Apple、CodeWeavers 無關。遊戲帳號發生的任何問題需自行負責。

## 需要什麼

| | |
|---|---|
| 晶片 | Apple 晶片（M1 或更新）。不支援 Intel Mac |
| macOS | 建議 27。已確認 26.6 或以上版本可以啟動遊戲。在 macOS 26.2 上遊戲視窗不會出現，只有記憶體不斷增加（[#6](https://github.com/SELCORE/silver-palace-launcher/issues/6)）。同一台 Mac 更新到 macOS 27 後可以啟動。26.3 到 26.5 尚未測試。啟動器本身可在 14 Sonoma 以上打開，低於 27 時會在開始遊戲前提示一次更新 |
| Rosetta 2 | 必要。在「終端機」執行 `softwareupdate --install-rosetta --agree-to-license` |
| 儲存空間 | 遊戲需 115 GB（官方 PC 規格需求，依 macOS 的算法約 124 GB），Wine 約 1 GB。下載遊戲前啟動器會檢查剩餘空間 |
| Apple GPTK | 建議安裝（請見下方 [D3DMetal](#d3dmetal-apple-gptk)） |

### Mac 預估規格（估計）

這些是估計值，不是測試出的極限。它們依據下面 [Mac 相容性](#mac-相容性目前收到的回報) 表中的回報，野外和戰鬥的數據會隨回報陸續補上。遊戲是 Windows PC 遊戲，透過 Wine 和 Rosetta 2 執行，所以 Mac 需要比官方 Windows 配備（最低 GTX 1060 和 12 GB 記憶體，建議 RTX 3060 和 16 GB）更寬裕。

| | 最低（估計） | 建議（估計） | 已測試 |
|---|---|---|---|
| 晶片 | M1 Pro、M2 Pro、M3、M4 | M3 Max、M4 Pro、M5 Pro 或更新 | M5 Pro（16 核心 GPU） |
| 記憶體 | 16 GB（8 GB 的 Mac 預計執行不順） | 24 GB 或以上 | |
| macOS | 26.6 | 27 或更新 | 27 |
| 剩餘空間 | 遊戲 115 GB + Wine 約 1 GB | 同左，並留出修補檔空間 | |
| Silver Wine | 低規格版（下載約 56 MB，磁碟少佔約 1 GB；不會更快） | 標準版 | 兩者 |
| 遊戲設定 | 低畫質、開啟超解析度、限制 30 FPS | 高畫質、DLSS（MetalFX）、60 FPS | 標題畫面，3600x2338，高畫質：60 Hz 下 60 FPS（GPU 每幀約 12 ms）；120 Hz 下用 DLSS（MetalFX）107-120 FPS。60 FPS 時遊戲使用約 2.2-2.8 GB 記憶體和 1.5-2.5 個 CPU 核心 |

### Mac 相容性（目前收到的回報）

玩家和開發者在自己的 Mac 上看到的結果。每列一份回報。表中沒有的 Mac 也可能可以執行。

| Mac | 晶片 | 記憶體 | macOS | 圖形 | 結果 | 說明 | 來源 |
|---|---|---|---|---|---|---|---|
| MacBook Pro (Mac17,9) | M5 Pro, 16-core GPU | 24 GB | 27.0.1 | DXMT | ✅ 可以玩 | 12/14 實際遊玩，用 Metal HUD 測量（未記錄場景，幀率封頂 60）：平均 50-58 FPS；較長的幾局裡最低的一秒為 10-36 FPS。Metal HUD 的程序記憶體最高約 16 GB | 開發者 |
| Mac17,2 | M5 | 16 GB | 27.2.1 | D3DMetal 4.0 beta 4 | ✅ 可以玩 | 與 26.2 那一列是同一台 Mac，升級 macOS 後可以啟動。遊戲內網頁（使用者中心）在 DX11 下會讓遊戲關閉，v0.3.32 已修正 | [#6](https://github.com/SELCORE/silver-palace-launcher/issues/6), [#12](https://github.com/SELCORE/silver-palace-launcher/issues/12) |
| Mac mini | M6 (as reported) | 16 GB | 27.2 | D3DMetal 4.0 beta 4 | ✅ 可以玩 | 4K 螢幕（1 倍）：從 v0.3.21 起搭配 MetalFX 以 3840x2160 繪製 | [#8](https://github.com/SELCORE/silver-palace-launcher/issues/8) |
| Mac16,9 | M4 Max | 64 GB | 27.2.1, 26.6.2 | DXMT, D3DMetal 3.0 | ⚠️ 可以玩，有問題 | 兩個版本都能開啟遊戲視窗。把預設瀏覽器從 Safari 換成 Chrome 後才能登入 | [#7](https://github.com/SELCORE/silver-palace-launcher/issues/7) |
| MacBook Pro | M5 Max, 32-core GPU | — | 27.2.1 | D3DMetal 3.0 | ⚠️ 可以玩，有問題 | 4K 極高 + DLSS 品質：約 15 分鐘後在對話場景中 GPU 當住。關閉 MetalFX、體積霧和光照調到中後正常 | Reddit |
| — | M4 Pro | — | 27.2.1 | D3DMetal, DX11 | ⚠️ 可以玩，有問題 | DX11 下遊戲內登入頁面是黑的。DirectX 設為自動或 DX12 後正常 | Discord |
| Mac17,3 | M5 | 16 GB | 26.6.2 | DXMT | ✅ 可以玩 | 回報者玩過，說執行流暢 | [#11](https://github.com/SELCORE/silver-palace-launcher/issues/11) |
| Mac17,2 | M5 | 16 GB | 26.2 | DXMT, D3DMetal | ❌ 遊戲視窗不出現 | 兩種引擎下記憶體都以每秒約 125 MB 增加，視窗始終不出現 | [#5](https://github.com/SELCORE/silver-palace-launcher/issues/5), [#6](https://github.com/SELCORE/silver-palace-launcher/issues/6) |
| Mac16,6 | M4 Max | 36 GB | 15.5 | D3DMetal 3.0 | ❌ 遊戲視窗不出現 | 記憶體以每秒約 100 MB 增加到 27 GB，視窗不出現 | [#9](https://github.com/SELCORE/silver-palace-launcher/issues/9) |

尚無回報：macOS 26.3 到 26.5、8 GB 記憶體的 Mac、M1 和 M2 晶片，以及野外和戰鬥中的 FPS 與記憶體。**加入你的 Mac：** 開啟 **設定 > 圖形 > Metal HUD**，讓遊戲保持在最前面玩一陣子，然後選擇 **回報問題 > 運作正常：分享我的 Mac 的結果**。回報會包含你的 Mac、macOS 和設定，以及上一局每分鐘的記憶體、CPU 和 FPS（視窗出現後的前 5 分鐘，通常是標題和登入，會分開計算）。不開 Metal HUD 時只有記憶體和 CPU。

## 安裝

1. 從 [Releases](https://github.com/SELCORE/silver-palace-launcher/releases/latest) 下載 `SilverPalaceLauncher.dmg`。
2. 打開磁碟映像檔，將 **Silver Palace Launcher** 拖到「應用程式」資料夾。
3. 從「應用程式」打開。這個 App 未經公證，第一次打開時 macOS 會阻擋。請到 **系統設定 > 隱私權與安全性** 按一次 **強制打開**。

## 開始使用

第一次打開時會詢問啟動器的語言。可從遊戲支援的 12 種語言中選擇，之後也能在 **設定 > 啟動器** 中變更。

右下角的大按鈕會顯示下一步要做的事，依序按下即可。

1. **開始準備**：下載為 Silver Palace 建置的 Wine（Silver Wine），並建立 Windows 環境。
2. **下載**：從[官方網站](https://silverpalace.elementagames.com)下載 PC 安裝程式，在 Wine 中執行以安裝官方啟動器，接著直接進入第 3 步。安裝程式的步驟與條款同意請自行完成。
3. **下載遊戲**：官方啟動器會隱藏視窗，在背景下載遊戲（約 42 GB）。進度會顯示在左側卡片上。
4. **開始遊戲**：隱藏的官方啟動器會啟動遊戲。遊戲必須由官方啟動器啟動才能執行，所以本啟動器會代你按下官方啟動器的開始按鈕。帳號登入在遊戲內進行。

遊戲更新也由官方啟動器在背景完成。想看官方啟動器的畫面時，請按 **顯示啟動器**。

## D3DMetal (Apple GPTK)

Silver Palace 是虛幻引擎 5 遊戲，因此預設圖形引擎是支援 DirectX 12 的 D3DMetal。D3DMetal 無法再散布，需要自行下載：在 [developer.apple.com](https://developer.apple.com/download/all/?q=Evaluation%20environment%20for%20Windows%20games) 以 Apple 帳號下載「Evaluation environment for Windows games」，然後在 **設定 > 圖形** 中匯入。沒有的話，會使用 DXMT 以 DirectX 11 模式啟動。

## 設定（⌘,）

- **遊戲**：已安裝的遊戲和官方啟動器、遊戲資料夾檢查、DirectX（自動/DX11/DX12）、遊戲參數
- **Wine**：使用中的 Wine、winecfg、Wine 終端機、C 槽
- **圖形**：D3DMetal/DXMT、MetalFX、匯入 D3DMetal、Retina、Metal HUD、macOS 遊戲模式
- **啟動器**：語言、遊戲結束後的動作、選單列圖像與快速鍵、遊戲時數、背景、更新
- **進階**：輸入、疑難排解、反作弊、資料存放位置、清理、解除安裝

**進階 > 反作弊** 中的 **tpshell 相容處理** 在新安裝時預設關閉（自 0.3.27 起，既有設定不變）。它會向騰訊保護殼提供兩個 ntdll 函式的替代函式；若反作弊將此視為竄改，帳號可能會被停權。

## 便利功能

- **選單列圖像**：狀態與今天的遊戲時數、開始遊戲、截圖、強制結束、回報問題
- **快速鍵**：⌘⇧9 擷取遊戲視窗（儲存到「圖片 > Silver Palace」），⌃⌥⌘G 強制結束遊戲、官方啟動器與 Wine
- **遊戲期間**：啟動器視窗會縮到 Dock，遊戲結束後再出現（可以更改）
- **遊戲時數**：今天、最近 7 天、總計。只記錄在這台 Mac 上
- **卡住偵測**：遊戲視窗超過 30 秒沒有回應時會提醒你，也可以設定再等 1 分鐘後自動關閉
- **記憶體守護**：在遊戲視窗出現之前，啟動器會把它啟動的所有 Wine 程序（遊戲、官方啟動器、Wine 服務）的記憶體加總，算法與「活動監視器」相同。如果在沒有視窗的情況下超過 Mac 記憶體的 70%（記憶體壓力為「嚴重」時為 40%），它會先暫停遊戲，儲存一份用於問題回報的記憶體紀錄，然後在 macOS 開始暫停 App 之前關閉遊戲。已經顯示過視窗的遊戲不會因為記憶體用量而被關閉
- **診斷記錄與圖形檢查**: 如果遊戲視窗始終不出現，請在 設定 > 進階 中開啟「診斷記錄」，然後按一次開始遊戲。啟動器會把 Wine 和圖形引擎的動作（錯誤、缺少的功能、載入的 DLL、例外）記錄到有大小上限的記錄檔中。每次產生問題回報時，還會在不啟動遊戲的情況下執行一次簡短的圖形檢查（GPU 時鐘是否回應、圖形引擎回報的數值），並在報告開頭放一段只含最關鍵內容的摘要，即使報告因 GitHub 連結長度被截斷也能保留下來。不會更動遊戲檔案。
- **回報問題**：產生隱藏個人資訊的英文報告，並可作為 GitHub Issue 送出；說明可以用中文填寫
- **文字輸入修正**：避免遊戲內的中文、日文、韓文輸入被拆散
- **儲存空間**：可以把資料夾（Wine、Windows 環境、遊戲）移到外接 SSD，也可以清理或解除安裝

## 啟動器更新

啟動時會檢查新版本，有新版本時會先顯示更新內容再更新。會核對下載檔案的總和檢查碼與簽名，並保留替換前的版本，可在 **設定 > 啟動器** 中還原。

## 遇到問題時

- 遊戲畫面變黑或看似卡住時，請按一下遊戲視窗，把它移到最前面。被其他視窗遮住時，遊戲會停止繪製。
- 若仍無法解決，請透過 **設定 > 進階 > 回報問題…** 傳送報告。
- 命令列、建置、Wine 執行環境等技術內容請見[英文 README](../README.md)。
