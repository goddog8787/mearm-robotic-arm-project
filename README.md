# MeArm 機械手臂專題

四連桿 MeArm 機構四軸機械手臂開發 — 115 學年度專題

以 Arduino Uno R3、伺服馬達與雙軸搖桿模組，控制一台由 PLA 3D 列印殼體與連桿組成的四軸機械手臂。本專題採工程設計流程（Engineering Design Process, EDP）與專題式學習（Project-Based Learning, PBL），完整記錄從**提出設計、提出問題、解決問題到反思優化**的過程。

> **成果展示頁：** https://goddog8787.github.io/mearm-robotic-arm-project/ （含手臂照片與小論文 PDF 下載）
>
> 專題全文見 [`docs/paper.md`](docs/paper.md)，組裝與校準步驟見 [`docs/assembly-and-calibration.md`](docs/assembly-and-calibration.md)。

## 摘要

傳統工業機械手臂造價昂貴、學習門檻高。開源 MeArm 以簡潔的平行四邊形四連桿機構，提供低成本、易組裝的替代方案。本專題參考 MeArm 開源設計，以 Onshape 繪製零件並以 PLA 3D 列印製作殼體與連桿，使用 MG996（底座）與 SG90（其餘三軸）伺服馬達驅動，並以雙軸搖桿擴充模組作為操作介面，實現底座旋轉、大臂、小臂與夾爪四軸的直觀控制。

實作過程中最關鍵的發現是：**機構組裝精度直接決定控制成敗**。關節螺絲太鬆會造成連桿晃動與角度誤差，太緊則使連桿轉不動、馬達抖動甚至堵轉；伺服馬達搖臂（horn）的鎖定角度若未事先找好，歸位位置會偏移，某一方向的可動角度被提前用完。本專題針對這兩個問題建立了「先歸位、再鎖定、後驗證」的組裝校準流程，並將軟體角度限位設定在機械限位之內，保留安全餘裕。

![MeArm 機械手臂實體全貌](images/01-overview.jpg)

*圖 1：MeArm 機械手臂實體。藍色 PLA 四連桿機構、黑色齒輪夾爪、黃色底座，前方為雙軸搖桿擴充模組。*

![四連桿關節螺絲特寫](images/05-joint-screw.jpg)

*圖 2：四連桿活動接點特寫。接點以螺絲與六角螺帽鎖付，鬆緊度直接影響轉動順暢度與角度精度（見問題與解決文件）。*

![齒輪夾爪特寫](images/07-gripper-closeup.jpg)

*圖 3：齒輪傳動夾爪特寫。SG90 帶動雙齒輪同步開合兩側爪指。*

## 專題流程總覽

| 階段 | 內容 | 文件 |
| --- | --- | --- |
| 一、定義問題 | 為什麼做、要解決什麼、目標與學習預期 | [專題小論文 §1](docs/paper.md#第一階段專題啟動與定義問題) |
| 二、提出設計 | 四連桿機構原理、元件選型、電路與程式架構 | [設計提出](docs/design.md) |
| 三、設計實作 | 3D 列印、組裝、接線、搖桿控制程式 | [組裝與校準 SOP](docs/assembly-and-calibration.md) |
| 四、提出問題與解決 | 螺絲鬆緊、歸位角度、馬達方向、電源抖動等問題的分析與解法 | [問題與解決](docs/problems-and-solutions.md) |
| 五、測試評估 | 單軸、運動範圍、夾爪與人機互動測試 | [測試紀錄表](tests/test-record.md) |
| 六、反思與展望 | 學習反思、限制與未來改進方向 | [反思與結論](docs/reflection.md) |

## 系統架構

```text
雙軸搖桿模組（A0–A3 類比訊號）
        │
        ▼
Arduino Uno R3 ── 死區判斷（400 / 600）── 角度增減（每次 ±2°）── 軟體限位
        │
        ├── D6 → M1 底座旋轉（MG996，輸出反轉 180 − val）
        ├── D7 → M2 大臂（SG90）
        ├── D5 → M3 小臂（SG90）
        └── D9 → M4 夾爪（SG90）
        │
        ▼
四連桿 MeArm 機構（PLA 3D 列印）→ 末端夾爪
```

## 四軸角度設定（現行程式）

角度限位取自實作程式 `30620.ino`，為目前手臂實際可用的範圍。**軟體限位必須小於機械限位**，校準方法見 [組裝與校準 SOP](docs/assembly-and-calibration.md)。

| 軸 | 功能 | 馬達腳位 | 搖桿腳位 | 歸位角度 | 軟體限位 | 備註 |
| --- | --- | --- | --- | --- | --- | --- |
| M1 | 底座旋轉 | D6 | A0 | 67° | 5°–175° | 輸出反轉（180 − val） |
| M2 | 大臂 | D7 | A1 | 110° | 20°–165° | 馬達安裝方向顛倒，方向已於實測校正 |
| M3 | 小臂 | D5 | A2 | 90° | 20°–165° | 死區 500 / 700，待重新校準中立點 |
| M4 | 夾爪 | D9 | A3 | 90° | 75°–145° | 開合範圍較窄，避免夾爪機構干涉 |

## 快速開始

1. 依 [硬體清單與接線](hardware/bom-and-wiring.md) 完成接線，伺服馬達使用外部 5V / 2A 電源供電。
2. **組裝前先做角度校準**：讓每顆馬達先轉到歸位角度，再鎖上搖臂螺絲（步驟見 SOP）。
3. 用 Arduino IDE 開啟 [`arduino/MeArm_Joystick_Control/MeArm_Joystick_Control.ino`](arduino/MeArm_Joystick_Control/MeArm_Joystick_Control.ino)，選擇 Arduino Uno 後上傳。
4. 開啟序列埠監控視窗（9600 baud），推動搖桿確認 M1–M4 角度輸出與手臂動作一致。

原始實作程式保留在 [`arduino/original_30620/30620.ino`](arduino/original_30620/30620.ino)，整理版程式保留了相同的歸位角度、限位與方向設定，僅將 `attach()` 移至 `setup()` 並將參數集中管理，方便後續校準修改。

## 專案結構

```text
.
├── README.md                     # 本頁：專題總覽
├── docs/
│   ├── paper.md                  # 專題小論文全文
│   ├── design.md                 # 提出設計：機構、電路、程式
│   ├── assembly-and-calibration.md  # 組裝與角度校準 SOP
│   ├── problems-and-solutions.md # 提出問題與解決問題
│   └── reflection.md             # 反思與結論
├── hardware/
│   └── bom-and-wiring.md         # 元件清單與接線表
├── arduino/
│   ├── MeArm_Joystick_Control/   # 整理版控制程式（建議使用）
│   └── original_30620/           # 原始實作程式（30620.ino）
├── tests/
│   └── test-record.md            # 角度校準與功能測試紀錄表
└── images/                       # 手臂照片（待補，見該資料夾說明）
```

## 目前狀態與待補事項

- [x] 四連桿機構設計與 PLA 3D 列印殼體完成
- [x] 四軸搖桿控制程式完成並實測可動
- [x] 螺絲鬆緊與歸位角度問題的解法整理成 SOP
- [x] 補上手臂實體照片：全貌、關節螺絲、接線與齒輪夾爪特寫（`images/`）
- [ ] 補上歸位姿態、各軸極限角度與夾爪抓取測試照片
- [ ] 完成四軸機械限位實測並回填測試紀錄表
- [ ] M3 搖桿中立點重新校準（目前死區 500 / 700 不對稱）
- [ ] 抓取測試：記錄可穩定抓取的物體重量與成功率

## 授權與致謝

本專題機構參考開源 MeArm 設計（Phenoptix / Benjamin Gray），零件以 Onshape 重新繪製並依所選馬達尺寸修改。本專案程式碼以 MIT License 釋出，僅供教育與學習用途。
