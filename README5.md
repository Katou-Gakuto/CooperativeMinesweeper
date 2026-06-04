# 🎮 協力マインスイーパー（C++コンソールゲーム）

---

## 📋 目次

- [概要](#overview)
- [担当箇所](#responsibilities)
- [開発環境](#environment)
- [プロジェクト規模](#project-scale)
- [使用技術](#technology)
- [システム構成](#architecture)
- [実装機能](#features)
- [技術的な工夫](#technical-points)
- [強み・アピールポイント](#appeal)
- [課題と解決策](#issues)
- [今後の改善点](#future)
- [プロジェクト情報](#project-info)
- [フォルダ構成](#folder-structure)
- [ファイル詳細](#file-details)
- [ビルド設定](#build-settings)
- [ビルド方法](#build)
- [実行方法](#run)
- [操作方法](#controls)

---

<a id="overview"></a>
## 📖 概要

C++で実装した**協力マインスイーパーゲーム**です。2人でリアルタイム通信しながら協力してプレイするコンソールアプリケーションです。

### 🎯 ゲームの特徴

- **ホスト/ゲスト方式**でTCP/IP接続
- **独自ルール**: 数字が一部表示されない
- **情報共有が必要**: お互いの情報を共有し合いながら協力プレイ
- **旗設置・疑いマーキング**: 0-9の疑い度で情報を伝え合う

### 🔗 GitHub

https://github.com/Katou-Gakuto

---

<a id="responsibilities"></a>
## 👤 担当箇所

### 📡 winsock_wrapperのインターフェース変更
- `Send()`の引数を`std::string` → `std::vector<char>`に変更
- `Receive()`の返り値を`std::string` → `std::vector<char>`に変更
- 呼び出し元（`MineSweeper`）のシリアライズ処理を変更
- バイナリデータの送受信を可能にするインターフェース設計

### 🎮 ゲームロジック全体（MineSweeperクラス）
- ゲームループ制御（60FPS固定）
- ゲーム状態管理（5つの状態遷移）
- セルデータ管理（2次元ベクトル）
- 通信同期（別スレッドでの受信、メインスレッドでの送信）
- 描画処理（ANSIエスケープシーケンス）
- ゲームロジック（爆弾配置、セル開放、旗設置、疑いマーキング）
- 爆発アニメーション
- 通信データのシリアライズ（構造体 → `std::vector<char>`）

### ⌨️ 入力システム（KeyStateクラス）
- キーボード入力管理（文字キー、特殊キー、テンキー）
- マウス入力管理（ボタン、ホイール、移動）
- 入力状態の3種類管理（NOW/DOWN/UP）
- マインスイーパー固有の入力マッピング

### ⏱️ 時間管理（TIME_DATA構造体）
- 時間管理用の構造体
- Time（ミリ秒）とCount（カウンタ）のunion
- 演算子オーバーロード（+, -, <, >, == 等）

### 📦 通信データ構造（CommunicationData.h）
- 通信データ構造の定義
- 通信種類のenum（CELL_DATA, SELECT_POS, GAME_RULE等）
- セル情報、選択座標、ゲームルールの構造体

### 📊 ゲームデータ構造（MineSweeperData.h）
- ゲーム内で使用する全データ構造の定義
- PLAYER_TYPE, GAME_STATE, CELL_STATE等のenum
- VECTOR_2, ONE_CELL_DATA, GAME_RULE, PLAYER_DATA等の構造体

### 🔑 入力データ定義（KeyStateData.h）
- 入力関連の全定義
- FLAG_TYPE（NOW/DOWN/UP）
- KEY_MINE_SWEEPER_TYPE（ゲーム固有キー）
- キーボード、マウスの種別定義

---

<a id="environment"></a>
## 💻 開発環境

| 項目 | 内容 |
|-----|------|
| **OS** | Windows 11 |
| **IDE** | Visual Studio 2022 |
| **言語** | C++ |
| **ライブラリ** | Winsock2, C++標準ライブラリ |

---

<a id="project-scale"></a>
## 📏 プロジェクト規模

| 項目 | 内容 |
|-----|------|
| **開発期間** | 2週間 |
| **開発形態** | 個人開発 |
| **コード行数** | 約1,500行 |
| **クラス数** | 4つの主要クラス（MineSweeper, KeyState, BIT_FLAG, XmlArrange） |
| **構造体数** | 10以上のデータ構造体 |

---

<a id="technology"></a>
## 🛠️ 使用技術

### 🔧 C++機能
- C++11/14/17の機能（enum class, constexpr, auto, range-based for等）
- テンプレートメタプログラミング
- SFINAE（std::enable_if）
- RAIIパターン
- 演算子オーバーロード
- スマートポインタ（一部使用）

### 🧵 並列処理
- std::thread（通信受信スレッド）
- std::mutex（スレッド同期）
- std::lock_guard（RAIIによるロック管理）

### 📡 通信
- Winsock2 API
- TCP/IPソケット通信
- バイナリデータのシリアライズ

### 🎨 グラフィック
- ANSIエスケープシーケンス
- コンソール描画
- カーソル制御

### ⚙️ その他
- Windows API（GetAsyncKeyState等）
- chronoライブラリ（時間管理）
- randomライブラリ（乱数生成）

---

<a id="architecture"></a>
## 🏗️ システム構成

### 🔄 ゲームループ

```
main.cpp
└── while (mineSweeper->GetGameLoopFlag())
    ├── GameProcessIsConfirmation()  // フレームレート制御（17ms）
    ├── Update()                      // 更新処理
    └── Draw()                        // 描画処理
```

**⏱️ フレームレート制御:**
- 1フレーム = 17ms（約60FPS）
- `GameProcessIsConfirmation()`で経過時間をチェック
- Windowsメッセージ処理（`PeekMessage`）を挟む

### 📝 更新処理

```
Update()
├── KeyState::Update()              // 入力状態更新
├── CommunicationReceivedData()     // 通信データ受信処理
├── ゲーム状態変化チェック
└── ゲーム状態別処理（switch文）
    ├── IN_COMMUNICATING: 通信接続
    ├── GAME_SETTING: フィールド設定
    ├── GAME_LOOP: ゲームプレイ
    ├── GAME_OVER_EXPLOSION: 爆発アニメーション
    └── RESULT: リザルト選択
```

### 🖼️ 描画処理

```
Draw()
├── 画面リセットチェック（Ctrl+R）
├── ゲーム状態別描画（switch文）
│   ├── GAME_SETTING: 設定画面
│   ├── GAME_LOOP: ゲーム画面
│   ├── GAME_OVER_EXPLOSION: 爆発画面
│   └── RESULT: リザルト画面
├── DrawStateChange()          // 状態変化時のヘッダー描画
├── DrawAllCell()              // 全セル描画
├── DrawSelectPos()            // 選択位置描画（自分と相手）
└── DrawResult()               // リザルト選択肢描画
```

**⚡ 描画最適化:**
- `cellDataChangeFlag`で変更されたセルのみ再描画
- ANSIエスケープシーケンスでカーソル移動（全画面再描画を回避）
- 選択位置の前回座標を保存して差分描画

### ⌨️ 入力処理

```
KeyState::Update()
├── SetKey_Board()         // キーボード入力
│   ├── 文字キー（A-Z, 0-9）
│   ├── 特殊キー（Enter, Space, ESC等）
│   ├── 修飾キー（Shift, Ctrl, Alt）
│   └── テンキー
├── SetKey_Mouse()         // マウス入力
│   ├── ボタン（左/右/ホイール）
│   ├── 移動方向
│   └── ホイール回転
└── SetKey_MineSweeper()   // マインスイーパー用マッピング
    ├── WASD/矢印 → 上下左右移動
    ├── H → 開ける
    ├── F → 旗設置
    ├── 0-9 → 疑い度マーキング
    ├── Q+P → ゲーム開始
    ├── Alt → サイズ変更モード
    └── Ctrl+R → 画面リセット
```

**🎯 入力状態管理:**
- **NOW:** 現在押している
- **DOWN:** 押し始めた瞬間
- **UP:** 離した瞬間

### 🎬 シーン管理

```
GAME_STATE（enum class）
├── IN_COMMUNICATING
│   └── StartCommunication() → GAME_SETTING
│
├── GAME_SETTING
│   ├── CellSizeAndStartPosSetting()
│   └── ゲーム開始決定 → GAME_LOOP
│
├── GAME_LOOP
│   ├── ゲームクリア → RESULT
│   └── 爆弾踏む → GAME_OVER_EXPLOSION
│
├── GAME_OVER_EXPLOSION
│   └── 爆発完了 → RESULT
│
└── RESULT
    ├── もう一度遊ぶ → GAME_SETTING
    ├── 終了 → ループ終了
    └── 違う人と遊ぶ → IN_COMMUNICATING
```

### ⏱️ 時間管理

```
TIME_DATA構造体
union {
    struct {
        uint32_t Time;   // ミリ秒
        uint32_t Count;  // カウンタ
    };
    uint64_t Full;
};
```

**📍 使用箇所:**
1. フレームレート制御（17msごとに更新）
2. 爆発アニメーション（250msごとに絵柄変更）
3. セル爆発アニメーション（各セル独立で250msごとに切り替え）

---

<a id="features"></a>
## ✨ 実装機能

### 📡 通信接続
- ホスト/ゲストの選択
- ホスト: ポート12345で待ち受け
- ゲスト: IPアドレスを指定して接続
- 接続リトライ（500ms間隔で再試行）

### ⚙️ フィールド設定
- フィールドサイズ設定（縦×横）
- 開始位置設定
- 爆弾数の自動計算（(縦×横 - 9) / 4）
- WASDでサイズ変更、Alt+方向キーで開始位置変更

### 🎮 ゲームプレイ
- 爆弾配置（ランダム、開始位置周辺9マス除外）
- セル開放（再帰的オープン）
- 旗設置（爆弾の可能性を示す）
- 疑いマーキング（0-9の疑い度、色分け表示）
- 選択位置同期（自分と相手のカーソルをリアルタイム表示）

### 📜 ゲームルール
- プレイヤーごとに見える数字が異なる（drawNumberFlagによる制御）
- 周囲爆弾数が表示されるセルとされないセルがある
- 情報共有が必要な協力プレイ仕様

### 🏁 ゲーム終了
- ゲームクリア判定（全ての安全なセルを開放）
- 爆発アニメーション（爆弾を踏んだ場合）
- リザルト画面（クリア/ゲームオーバー表示）

### 🔄 リザルト画面
- もう一度遊ぶ（同じ相手で再戦）
- 終了（アプリケーション終了）
- 違う人と遊ぶ（通信切断して新規接続）

### 🔧 その他
- 画面リセット機能（Ctrl+R）
- 座標ラベル表示（行番号、列番号）

---
<a id="technical-points"></a>
## 💡 技術的な工夫

### 1️⃣ マルチスレッド通信

**実装:**
```cpp
// 受信スレッド（ブロッキング）
void CommunicationDataGetProcess() {
    while (!mbCommunicationEndFlag) {
        std::vector<char> communicationCharData = Receive();  // ブロック
        mmtCommunicationDataMutex.lock();
        mstOneCommunicationData.push_back(...);
        mmtCommunicationDataMutex.unlock();
    }
}

// メインスレッドで非同期処理
void CommunicationReceivedData() {
    std::lock_guard<std::mutex> lock(mmtCommunicationDataMutex);
    // 処理
}
```

**✨ 工夫点:**
- 受信処理を別スレッドで分離し、メインスレッドをブロックしない
- ミューテックスでスレッドセーフなデータ共有
- 受信データをキューに貯め、Updateで一括処理

---

### 2️⃣ 差分描画

**実装:**
```cpp
// 変更フラグチェック
if (!sellData->cellDataChangeFlag && (sellData->cellState != CELL_STATE::EXPLOSION)) {
    return;  // 変更がないなら描画スキップ
}

// 描画後にフラグクリア
sellData->cellDataChangeFlag = false;
```

**✨ 工夫点:**
- `cellDataChangeFlag`で変更されたセルのみ再描画
- ANSIエスケープシーケンスでカーソル移動（全画面クリアを回避）
- 選択位置の前回座標を保存して差分更新

---

### 3️⃣ 入力抽象化

**実装:**
```cpp
// OS依存部分
SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::A, KEY_BOARD_WORD::A);

// ゲーム固有マッピング
mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= 
    ((GetWordKey_Board(KEY_BOARD_WORD::W) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::UP);
```

**✨ 工夫点:**
- OS依存の`GetAsyncKeyState`を隠蔽
- ゲーム固有の入力マッピングを別レイヤーで管理
- 3つの入力状態（NOW/DOWN/UP）を統一的に管理
- 汎用的な設計（他のゲームでも使用可能）

---

### 4️⃣ 状態マシンパターン

**実装:**
```cpp
// 状態変化チェック
if (meGameState != meNextGameState) {
    meGameState = meNextGameState;
    DrawStateChange();  // 状態変化時の初期化描画
}

switch (meGameState) {
    case GAME_STATE::GAME_LOOP:
        // ゲームループ処理
        break;
}
```

**✨ 工夫点:**
- 現在状態と次状態を分離して、Update内で一括遷移
- 各状態の処理をswitch文で分離
- 状態変化時の初期化処理を集約

---

### 5️⃣ 通信データシリアライズ

**実装:**
```cpp
// 構造体からバイト配列に変換
std::vector<char> CommunicationStructDataToCommunicationCharData(ONE_COMMUNICATION_DATA oneCommunicationData) {
    std::vector<char> communicationCharData;
    communicationCharData.reserve(16);  // サイズ固定
    
    communicationCharData.push_back((char)oneCommunicationData.communicationDataType);
    // 各フィールドをシリアライズ
    memcpy(&communicationCharData[1], &oneCommunicationData.cellData.x, sizeof(int));
    // ...
    
    return communicationCharData;
}
```

**✨ 工夫点:**
- 構造体を`std::vector<char>`に変換してバイナリ送信
- 通信種類ごとにデータ構造を分離
- データサイズの最適化

---

### 6️⃣ ビット演算最適化

**実装:**
```cpp
// 256個のキーを32バイト（unsigned long long）で管理
BIT_FLAG<unsigned long long> mullWordFlags[FLAG_TYPE::MAX];

// ビットシフトで高速アクセス
flags |= ((T)1 << number);
```

**✨ 工夫点:**
- 1キー=1ビットでメモリ効率化
- ビット演算で高速なフラグ操作
- 複数キーの同時押しを1変数で管理

---

### 7️⃣ BFSによる再帰的セル開放

**実装:**
```cpp
std::queue<VECTOR_2> nextCheckCell;

// 周囲爆弾数0ならキューに追加
if (mstAllCellData[openCellPos.y][openCellPos.x].surroundingBombNumber == 0) {
    nextCheckCell.push(openCellPos);
}

// キューでBFS的に探索
while (!nextCheckCell.empty()) {
    VECTOR_2 checkPos = nextCheckCell.front();
    nextCheckCell.pop();
    // 周囲8マスをチェック
}
```

**✨ 工夫点:**
- 周囲爆弾数0のセルのみ再帰
- queueを使用してスタックオーバーフロー回避
- 既に開いたセルはスキップ

---

### 8️⃣ RAIIパターン

**実装:**
```cpp
MineSweeper::MineSweeper()
: mpKeyState(new KeyState())  // 確保
{
}

MineSweeper::~MineSweeper() {
    delete mpKeyState;  // 解放
}

// lock_guardでスコープ終了時に自動解放
std::lock_guard<std::mutex> lock(mmtCommunicationDataMutex);
```

**✨ 工夫点:**
- コンストラクタでリソース確保
- デストラクタでリソース解放
- `std::lock_guard`でmutexの自動解放

---

### 9️⃣ メモリ効率化

**実装:**
```cpp
// unionによるメモリ共有
union {
    struct {
        uint32_t Time;
        uint32_t Count;
    };
    uint64_t Full;
};

// reserveによる事前確保
mstAllCellData.reserve(mstGameRule.fieldSize.y);
bombInstallationPlaceCandidates.reserve(mstGameRule.fieldSize.y * mstGameRule.fieldSize.x);
```

**✨ 工夫点:**
- unionで64ビットを共有
- reserveでメモリ再確保を回避

---

### 🔟 ANSIエスケープシーケンス

**実装:**
```cpp
// カーソルを特定位置に移動して描画
std::cout << "\x1b[" << pos.y + mstDrawPos.y + 1 << ";" 
          << (pos.x * 3) + mstDrawPos.x + 1 + 1 << "H";
```

**✨ 工夫点:**
- カーソル移動で特定位置のみ更新
- `system("cls")`の使用を最小限
- 全画面再描画の回避

---

<a id="appeal"></a>
## 🌟 強み・アピールポイント

### 🧵 並列処理の実装経験
- マルチスレッド通信の実装（受信スレッド分離）
- std::mutexによるスレッド同期
- データ競合への理解と対策

### 🌐 リアルタイム同期の設計
- ネットワークゲーム開発の基礎理解
- 通信データのシリアライズ
- リアルタイム協力プレイの実現

### ⏱️ ゲームループの正確な制御
- 60FPS固定の実装
- 状態マシンパターンによるシーン管理
- 時間管理の正確性

### ⌨️ 入力システムの汎用的な設計
- OS依存の隠蔽
- 再利用可能なアーキテクチャ
- 3状態管理の実装

### ⚡ パフォーマンス最適化の意識
- 差分描画による負荷軽減
- ビット演算による効率化
- メモリ効率の考慮

### 🔧 低レベル理解
- ビット演算の活用
- メモリ管理（union、reserve）
- Winsock APIの使用
- Windows APIの使用

### 💻 C++の高度な機能の理解
- テンプレートメタプログラミング
- SFINAE（std::enable_if）
- enum class、constexpr
- RAIIパターン
- 演算子オーバーロード

---
<a id="issues"></a>
## 🔧 課題と解決策

### ❓ 課題: マルチスレッド通信の同期

**🔴 問題:** 受信スレッドとメインスレッドで同じデータにアクセスするため、データ競合が発生する可能性がある。

**✅ 解決:** 受信スレッドを分離し、ミューテックス（std::mutex）でデータ共有を実現。受信データをキューに貯め、Updateで一括処理することでスレッドセーフな通信同期を実現。

---

### ❓ 課題: 再帰的セル開放のスタックオーバーフロー対策

**🔴 問題:** 周囲爆弾数0のセルを再帰的に開ける際、フィールドが大きいとスタックオーバーフローする可能性がある。

**✅ 解決:** queueを使用したBFS（幅優先探索）実装に変更。スタックを使用しないため、スタックオーバーフローの心配がない。

---

### ❓ 課題: コンソール描画の負荷

**🔴 問題:** 全画面を毎フレーム再描画すると、描画負荷が高く、ちらつきが発生する。

**✅ 解決:** 差分描画とANSIエスケープシーケンスによる部分更新を実装。`cellDataChangeFlag`で変更されたセルのみ再描画し、カーソル移動で特定位置のみ更新することで、描画負荷を大幅に削減。

---

### ❓ 課題: 通信データのシリアライズ

**🔴 問題:** 構造体をそのまま送信できないため、バイト配列に変換する必要がある。

**✅ 解決:** 構造体を`std::vector<char>`に変換するシリアライズ関数を実装。通信種類ごとにデータ構造を分離し、バイナリデータの送受信を可能にした。

---

<a id="future"></a>
## 🚀 今後の改善点

### 📡 通信エラーハンドリングの強化
- 通信切断時の適切な処理
- タイムアウトの実装
- エラーメッセージの表示

### 🌐 クロスプラットフォーム対応
- 現在はWindows専用
- Linux/macOSへの対応
- プラットフォーム依存コードの分離

### ⚙️ 設定ファイルの外部化
- フィールドサイズ等の設定をファイルから読み込み
- ユーザー設定の保存

### 🧪 ユニットテストの追加
- 通信処理のテスト
- ゲームロジックのテスト
- 入力処理のテスト

---

<a id="project-info"></a>
## 📊 プロジェクト情報

### プロジェクト名
ConsoleApplication1（協力マインスイーパー）

### 開発者
Katou Gakuto

### 開発期間
2週間

### 開発形態
個人開発

### 対応プラットフォーム
- Windows 11
- Windows 10（動作確認済み）

### 必要な環境
- Visual Studio 2022
- Windows SDK
- C++17対応コンパイラ

### 依存ライブラリ
- Winsock2（Windows標準）
- C++標準ライブラリ

### 通信仕様
- プロトコル: TCP/IP
- ポート番号: 12345（固定）
- データ形式: バイナリ（std::vector<char>）

### ビルド構成
- Debug: デバッグ情報付き、最適化なし
- Release: 最適化あり、デバッグ情報なし

### 実行ファイル
- `実行環境/ConsoleGame.exe`

---

<a id="folder-structure"></a>
## 📁 フォルダ構成

```
ConsoleApplication1/
├── .git/                              # Gitリポジトリ
├── .vs/                               # Visual Studio設定
├── ConsoleGame/                       # ビルド出力先（Debug）
├── x64/                               # ビルド出力先（Release）
├── 実行環境/                           # 実行ファイル配置場所
│   └── ConsoleGame.exe                # 実行ファイル
└── 開発環境/                           # ソースコード
    ├── ConsoleApplication1.sln        # ソリューションファイル
    ├── ConsoleGame/                   # ゲームソースコード
    │   ├── BitFlag.h                  # ビットフラグテンプレート
    │   ├── CommunicationData.h        # 通信データ構造
    │   ├── KeyState.cpp               # 入力管理実装
    │   ├── KeyState.h                 # 入力管理ヘッダー
    │   ├── KeyStateData.h             # 入力データ定義
    │   ├── MineSweeper.cpp            # ゲームロジック実装
    │   ├── MineSweeper.h              # ゲームロジックヘッダー
    │   ├── MineSweeperData.h          # ゲームデータ構造
    │   ├── TimeData.h                 # 時間管理構造体
    │   └── winsock_wrapper.h          # Winsockラッパー
    └── XML_Excel/                     # ドキュメント生成ツール
        ├── XmlArrange.cpp             # XML解析実装
        ├── XmlArrange.h               # XML解析ヘッダー
        ├── XML_ForViewing.xlsm        # Excelマクロ
        └── _Excel.xml                 # XMLデータ
```

---

<a id="file-details"></a>
## 📄 ファイル詳細

### 🎮 ゲームロジック

#### MineSweeper.h / MineSweeper.cpp
- **役割:** ゲーム本体クラス
- **主な機能:**
  - ゲームループ制御
  - ゲーム状態管理
  - セルデータ管理
  - 通信同期
  - 描画処理
  - ゲームロジック（爆弾配置、セル開放等）
- **依存:** KeyState, CommunicationData, MineSweeperData, TimeData, winsock_wrapper

#### MineSweeperData.h
- **役割:** ゲームデータ構造定義
- **主な定義:**
  - PLAYER_TYPE（プレイヤー種別）
  - GAME_STATE（ゲーム状態）
  - CELL_STATE（セル状態）
  - VECTOR_2（2次元ベクトル）
  - ONE_CELL_DATA（セルデータ）
  - GAME_RULE（ゲームルール）
  - PLAYER_DATA（プレイヤーデータ）

---

### ⌨️ 入力システム

#### KeyState.h / KeyState.cpp
- **役割:** 入力管理クラス
- **主な機能:**
  - キーボード入力管理
  - マウス入力管理
  - 入力状態管理（NOW/DOWN/UP）
  - マインスイーパー固有入力マッピング
- **依存:** BitFlag, KeyStateData

#### KeyStateData.h
- **役割:** 入力データ定義
- **主な定義:**
  - FLAG_TYPE（入力状態）
  - KEY_MINE_SWEEPER_TYPE（ゲーム固有キー）
  - キーボードキー種別
  - マウスボタン種別

#### BitFlag.h
- **役割:** ビットフラグテンプレート
- **主な機能:**
  - ビット演算の抽象化
  - enum class対応
  - デバッグ時の範囲チェック

---

### 📡 通信

#### winsock_wrapper.h
- **役割:** Winsockラッパー
- **主な機能:**
  - Connect()（接続）
  - Send()（送信）
  - Receive()（受信）
  - CleanupNetwork()（終了処理）
- **仕様:**
  - ポート: 12345（固定）
  - プロトコル: TCP/IP
  - データ形式: std::vector<char>

#### CommunicationData.h
- **役割:** 通信データ構造定義
- **主な定義:**
  - COMMUNICATION_TYPE（通信種別）
  - COMMUNICATION_ONE_CELL_DATA（セル情報）
  - ONE_COMMUNICATION_DATA（通信データ）

---

### ⏱️ ユーティリティ

#### TimeData.h
- **役割:** 時間管理構造体
- **主な機能:**
  - Time（ミリ秒）とCount（カウンタ）のunion
  - 演算子オーバーロード（+, -, <, >, ==）

---

### 📊 ドキュメントツール

#### XmlArrange.h / XmlArrange.cpp
- **役割:** XML解析・Excel変換ツール
- **主な機能:**
  - XMLファイルの解析
  - Excel用XMLへの変換
  - デバッグビルド時のみ使用

---

<a id="build-settings"></a>
## ⚙️ ビルド設定

### Visual Studio プロジェクト設定

#### プラットフォーム
- **プラットフォーム:** x64
- **構成:** Debug / Release

#### C/C++ 設定
- **言語標準:** C++17
- **文字セット:** マルチバイト
- **警告レベル:** Level 3

#### リンカー設定
- **追加の依存ファイル:** ws2_32.lib（Winsock2）
- **サブシステム:** コンソール

#### デバッグ設定
- **作業ディレクトリ:** $(ProjectDir)..\実行環境
- **コマンド引数:** （なし）

---

<a id="build"></a>
## 🔨 ビルド方法

### Visual Studio 2022を使用する場合

1. `開発環境/ConsoleApplication1.sln`を開く
2. 構成を「Release」または「Debug」に設定
3. プラットフォームを「x64」に設定
4. 「ビルド」→「ソリューションのビルド」を選択
5. ビルド成功後、`実行環境/ConsoleGame.exe`が生成される

### コマンドラインを使用する場合

```bash
cd 開発環境
msbuild ConsoleApplication1.sln /p:Configuration=Release /p:Platform=x64
```

---

<a id="run"></a>
## 🚀 実行方法

### 手動実行

1. `実行環境/ConsoleGame.exe`をダブルクリック
2. ホストかゲストを選択
   - 🏠 ホスト: 「部屋を作る」を選択
   - 🚪 ゲスト: 「友達の部屋に入る」を選択し、IPアドレスを入力
3. 通信が確立したら、フィールドサイズと開始位置を設定
4. Q+Pでゲーム開始
5. WASDで移動、Hで開ける、Fで旗設置、0-9で疑いマーキング

### Visual Studio から実行

1. `開発環境/ConsoleApplication1.sln`を開く
2. 構成を「Debug」に設定
3. 「デバッグ」→「デバッグなしで開始」を選択

---

<a id="controls"></a>
## 🎮 操作方法

| キー | 機能 |
|-----|------|
| W / ↑ | 上移動 |
| S / ↓ | 下移動 |
| A / ← | 左移動 |
| D / → | 右移動 |
| H | セルを開ける |
| F | 旗設置/解除 |
| 0-9 | 疑いマーキング |
| Q + P | ゲーム開始（設定画面） |
| Alt + 方向キー | 開始位置変更（設定画面） |
| 方向キー | フィールドサイズ変更（設定画面） |
| Ctrl + R | 画面リセット |
| ESC | 終了 |

---

## 📄 ライセンス

個人開発プロジェクトです。
