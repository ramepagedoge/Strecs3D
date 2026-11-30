# Strecs3D 繁體中文版 (Traditional Chinese Fork)

> **專案說明**：本專案為 [tomohiron907/Strecs3D](https://github.com/tomohiron907/Strecs3D)（BSD 3-Clause 授權）之**繁體中文化分支版本（Fork）**，基於上游 **v2.1.0** 製作。  
> 新增完整繁體中文（台灣）使用者介面、Qt 多語系架構（`zh_TW` / `en` 即時切換）、Windows 繁體中文路徑相容性修復，以及 Windows 繁體中文安裝程式與免安裝可攜版。

[![Platform](https://img.shields.io/badge/platform-Windows%20(繁體中文版)-blue.svg)](#安裝方式)
[![License](https://img.shields.io/badge/license-BSD%203--Clause-blue.svg)](LICENSE)
[![Upstream](https://img.shields.io/badge/upstream-tomohiron907%2FStrecs3D%20v2.1.0-green.svg)](https://github.com/tomohiron907/Strecs3D)

[English README](README.md) | [日本語 README](README_JP.md)

---

## 專案簡介

**Strecs3D** 是一套專為 3D 列印設計的**有限元素應力填充最佳化前處理軟體（FEM-based Infill Optimizer）**。  
透過匯入 CAD 模型（`.step` / `.stp`）並設定固定約束與施力載重進行結構分析（或載入 `.vtu` 分析結果），Strecs3D 會依據應力分布自動將模型分割為多個不同填充密度的區域（高應力區高密度填充、低應力區低密度填充），並匯出可直接在主流切片軟體中開啟的 **3MF** 檔案，同時兼顧結構強度與材料節省。

![Strecs3D Screenshot](image/Strecs3D_screenshot.png)

---

## 本繁體中文版（Fork）特色與改進

1. **完整繁體中文化介面（預設 `zh_TW`）**
   - 採用標準 Qt 多語系架構（`translations/strecs3d_zh_TW.ts` + `QTranslator`），完整翻譯設計流程、3D 邊界條件設定對話框、屬性面板、應力－密度圖表、FEM 分析進度訊息與系統提示。
   - 支援於 **「系統設定」→「語言設定」** 隨時在 **繁體中文 (Traditional Chinese)** 與 **English** 之間切換（儲存於設定檔並提示重新啟動套用）。
2. **Windows 中文路徑相容性強化**
   - 修正 `SettingsManager` 在含有中文字元的 Windows 使用者名稱路徑下讀寫 `settings.json` 可能失敗的問題（改用 `QFile` UTF-8 讀寫）。
   - 修正系統設定中切片軟體、材料類型與填充圖案下拉選單的內部鍵值綁定（改以 `Qt::UserRole` 儲存內部鍵值），確保中文顯示與 3MF 匯出／FEM 參數完全相容。
3. **Windows 繁體中文安裝檔與免安裝可攜版**
   - 內建完整運行庫（Qt 6、VTK、Gmsh、OpenCASCADE、lib3mf、libzip、pugixml）及 CalculiX 求解器（`bin/ccx.exe` v2.22），安裝後即可直接執行完整 FEM 模擬與 3MF 匯出。

---

## 安裝方式（Windows 64-bit）

請前往本儲存庫的 [Releases 頁面](../../releases) 下載最新版本：

### 方式一：標準安裝精靈（推薦）
1. 下載 `Strecs3D-v2.1.0-zh-TW-Setup.exe`
2. 執行安裝精靈並依畫面指示完成安裝（支援繁體中文與英文安裝介面）
3. 安裝完成後可從桌面捷徑或「開始」功能表啟動 **Strecs3D**

### 方式二：免安裝可攜版
1. 下載 `Strecs3D-v2.1.0-zh-TW-Portable-win64.zip`
2. 解壓縮至任意資料夾（建議路徑不含過長字元）
3. 直接執行資料夾內的 `Strecs3D.exe`

---

## 基本操作流程

1. **匯入 STEP 模型**：於「設計流程」分頁拖曳或點擊匯入 `.step` / `.stp` 3D 模型。
2. **設定邊界條件**：
   - 點擊 **「新增固定約束」**，在 3D 模型上雙擊固定面以指定曲面 ID。
   - 點擊 **「新增施力載重」**，雙擊受力面設定力量大小（N）與方向（可選取參考邊線或反轉方向）。
   - 視需要點擊 **「選擇熱床底面」** 調整模型擺放方向後，點擊 **「套用邊界條件設定」**。
3. **結構模擬分析**：點擊 **「開始模擬」**，由內建 Gmsh 與 CalculiX 自動完成網格切分與應力分析。
4. **建立應力填充分區與匯出 3MF**：
   - 於右側「應力－填充密度滑桿」調整各區間填充密度（可於「系統設定」選擇目標切片軟體：**Bambu Studio** / **Cura** / **PrusaSlicer**）。
   - 點擊 **「產生填充分區」** 預覽分割結果。
   - 點擊右側 **「匯出 3MF」** 儲存檔案，直接拖入切片軟體即可切片列印！

---

## 從原始碼建置（Windows + Visual Studio 2022 + vcpkg）

```powershell
# 1. 取得本繁體中文版原始碼
git clone https://github.com/ramepagedoge/Strecs3D.git
cd Strecs3D

# 2. 透過 vcpkg 安裝相依套件（需已設定 VCPKG_ROOT）
vcpkg install --triplet=x64-windows --overlay-ports=.\ports

# 3. CMake 設定與 Release 編譯
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 `
  -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" `
  -DVCPKG_TARGET_TRIPLET=x64-windows
cmake --build build --config Release --parallel
```

> **提示**：執行 FEM 模擬需於執行檔同目錄的 `bin/` 子目錄內放置 CalculiX 的 `ccx.exe`。  
> 本專案可使用 `installer/Strecs3D.iss` 搭配 Inno Setup 6 封裝繁體中文安裝程式。

---

## 授權與致謝

- 本專案依原專案授權條款 **BSD 3-Clause License** 發佈，詳見 [LICENSE](LICENSE)。
- 原始專案開發者：**[tomohiron907](https://github.com/tomohiron907)** — 上游專案：[tomohiron907/Strecs3D](https://github.com/tomohiron907/Strecs3D)
- 本分支僅新增繁體中文化翻譯、多語系切換支援與 Windows 打包建置腳本。
