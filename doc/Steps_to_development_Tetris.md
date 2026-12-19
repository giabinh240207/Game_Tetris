# Steps to Development Tetris (OOP C++ & Raylib)

Tài liệu này trình bày chi tiết quá trình phát triển đồ án **Game Tetris** theo kiến trúc **Lập trình hướng đối tượng (OOP)** bằng **C++17** và thư viện **Raylib**, đồng thời **so sánh trực diện phiên bản nền tảng ban đầu (`update/OOP-for-game`) với phiên bản hoàn chỉnh hiện tại (`main`)**, kèm sơ đồ kiến trúc lớp mới nhất và bộ hình ảnh tài nguyên (Asset Pixel Art) thực tế đang được sử dụng trong game.

---

## Mục lục

1. [Tổng quan kiến trúc lớp OOP bản mới (`main` hiện tại)](#1-tổng-quan-kiến-trúc-lớp-oop-bản-mới-main-hiện-tại)
2. [So sánh trực diện: Bản cũ (`update/OOP-for-game`) vs Bản mới (`main`)](#2-so-sánh-trực-diện-bản-cũ-updateoop-for-game-vs-bản-mới-main)
   - [2.1. So sánh sơ đồ lớp OOP (Cũ vs Mới)](#21-so-sánh-sơ-đồ-lớp-oop-cũ-vs-mới)
   - [2.2. Bảng so sánh chi tiết kiến trúc, gameplay và kỹ thuật](#22-bảng-so-sánh-chi-tiết-kiến-trúc-gameplay-và-kỹ-thuật)
   - [2.3. So sánh trực quan giao diện & đồ họa bằng hình ảnh](#23-so-sánh-trực-quan-giao-diện--đồ-họa-bằng-hình-ảnh)
3. [12 bước xây dựng lõi game Tetris (đã cập nhật theo code `main`)](#3-12-bước-xây-dựng-lõi-game-tetris-đã-cập-nhật-theo-code-main)
4. [Các tính năng mở rộng & kiến trúc mới trên `main`](#4-các-tính-năng-mở-rộng--kiến-trúc-mới-trên-main)
   - [Bước 13: Hệ thống Quản lý & Vẽ Asset Pixel Art (`AssetManager`, `Assets/sprites/`, `Effects/`)](#bước-13-hệ-thống-quản-lý--vẽ-asset-pixel-art-assetmanager-assetssprites-effects)
   - [Bước 14: Quản lý Giao diện Đa màn hình, Cửa sổ Động & Countdown (`UIManager`, `UIConstants`)](#bước-14-quản-lý-giao-diện-đa-màn-hình-cửa-sổ-động--countdown-uimanager-uiconstants)
   - [Bước 15: Hồ sơ Người chơi, Cài đặt, Phím điều khiển & Bảng xếp hạng](#bước-15-hồ-sơ-người-chơi-cài-đặt-phím-điều-khiển--bảng-xếp-hạng)
   - [Bước 16: Kiến trúc Đấu hai bàn (Polymorphism) & Trí tuệ nhân tạo (AI Heuristic Search)](#bước-16-kiến-trúc-đấu-hai-bàn-polymorphism--trí-tuệ-nhân-tạo-ai-heuristic-search)
5. [Tổng kết 4 trụ cột OOP đã áp dụng trong phiên bản `main`](#5-tổng-kết-4-trụ-cột-oop-đã-áp-dụng-trong-phiên-bản-main)

---

## 1. Tổng quan kiến trúc lớp OOP bản mới (`main` hiện tại)

So với bản ban đầu chỉ có 5 lớp cơ bản, phiên bản `main` hiện tại đã được tổ chức thành **6 phân hệ (modules)** rõ ràng trong thư mục `src/` (18 cặp file `.h`/`.cpp`):
1. **Lõi hình học & Bàn chơi:** `Position`, `Block` (+ 7 lớp con `LBlock..ZBlock`), `Grid`, `RotationSystem`.
2. **Động cơ gameplay:** `Game`.
3. **Đấu hai bàn & Trí tuệ nhân tạo:** `VersusMatch` (lớp trừu tượng), `AIMatch`, `TwoPlayerMatch`, `TetrisAI`, `AIPlayer`.
4. **Dữ liệu & Cấu hình:** `Settings`, `ControlScheme`, `PlayerProfile`, `ScoreStore`.
5. **Tài nguyên đồ họa (Asset):** `AssetManager`, `UIConstants`.
6. **Điều phối màn hình & Giao diện:** `UIManager`.

```mermaid
classDiagram
    %% ===== 1. CORE GEOMETRY & GRID =====
    class Position {
        +int row
        +int col
        +Position(int row, int col)
    }

    class Block {
        +int id
        +map~int, vector~Position~~ cells
        -int cellSize
        -int rotationState
        -vector~Color~ colors
        -int rowOffset
        -int colOffset
        +Block()
        +Draw(int offsetX, int offsetY, const AssetManager* assets) void
        +DrawCentered(Rectangle bounds, const AssetManager* assets, float tileSize, Color tint) void
        +Move(int row, int col) void
        +GetCellPosition() vector~Position~
        +Rotate() void
        +UndoRotation() void
        +RotationState() int
        +RotationCenter() Position
        #GenerateRotations(int boxSize) void
    }

    class LBlock
    class JBlock
    class IBlock
    class OBlock
    class SBlock
    class TBlock
    class ZBlock

    Block <|-- LBlock
    Block <|-- JBlock
    Block <|-- IBlock
    Block <|-- OBlock
    Block <|-- SBlock
    Block <|-- TBlock
    Block <|-- ZBlock
    Block o-- Position

    class Grid {
        +int grid[20][10]
        -int numRows
        -int numColumns
        -int cellSize
        -vector~Color~ colors
        +Grid()
        +Initialize() void
        +Draw(int offsetX, int offsetY, const AssetManager* assets) void
        +IsCellOutside(int row, int col) bool
        +IsCellEmpty(int row, int col) bool
        +CanPlace(const Block& block) bool
        +ClearFullRows(vector~int~* clearedRows) int
        +AddGarbageRows(int count, int holeCol) bool
        +getCellSize() int
        -IsRowFull(int row) bool
        -ClearRow(int row) void
        -MoveRowDown(int row, int numRows) void
    }

    class RotationSystem {
        <<utility>>
        +TryRotate(Block& block, const Grid& grid, bool clockwise)$ bool
    }

    %% ===== 2. GAME ENGINE & PERSISTENCE =====
    class Settings {
        +array~int, 8~ keys
        +bool music
        +bool effects
        +bool shake
        +int track
        +float musicVolume
        +float sfxVolume
        +Load(path)$ Settings
        +Save(path) bool
        +Bind(Action, int key) bool
    }

    class ControlScheme {
        -array~vector~int~, 8~ keys
        +Bind(Action, int key) ControlScheme&
        +IsDown(Action) bool
        +IsPressed(Action) bool
        +VersusPlayerOne()$ ControlScheme
        +VersusPlayerTwo()$ ControlScheme
    }

    class PlayerProfile {
        <<utility>>
        +Load(path)$ string
        +Save(name, path)$ bool
        +Normalize(name)$ string
    }

    class ScoreStore {
        -path file
        -vector~ScoreEntry~ entries
        +ScoreStore(path)
        +Best() int
        +BestFor(name) int
        +Top(difficulty) vector~ScoreEntry~
        +Add(score, lines, diff, name) bool
    }

    class Game {
        +Grid grid
        +bool gameOver
        +bool paused
        +int score
        +Music music
        +Settings settings
        -vector~Block~ blocks
        -Block currentBlock
        -Block nextBlock
        -Block heldBlock
        -optional~ControlScheme~ controls
        -Texture2D lightningTexture
        +Game(bool enableAudio)
        +~Game()
        +StartNewGame(Difficulty) void
        +Draw(const AssetManager* assets) void
        +HandleInput() void
        +UpdateLockDelay() void
        +MoveBlockLeft() void
        +MoveBlockRight() void
        +MoveBlockDown() bool
        +HardDrop() void
        +RotateBlock(bool clockwise) void
        +HoldBlock() bool
        +ReceiveGarbage(int lines) void
        +TakeOutgoingGarbage() int
        +GetLevel() int
        +GetDropInterval() double
    }

    Game *-- Grid
    Game *-- Block
    Game *-- Settings
    Game o-- ControlScheme
    Game ..> RotationSystem : uses SRS

    %% ===== 3. AI & VERSUS POLYMORPHISM =====
    class TetrisAI {
        -HeuristicWeights weights
        -mt19937 rng
        +FindBestMove(grid, current, next, diff) AIMove
        -EnumeratePlacements(grid, block) vector~Block~
        -DropAndLock(grid, block, cleared) bool
        -EvaluateGrid(grid, cleared) double
        -BestFollowUpScore(grid, next, cleared) double
    }

    class AIPlayer {
        -TetrisAI brain
        -AIDifficulty difficulty
        -AIProfile profile
        -AIMove plan
        +Reset(AIDifficulty) void
        +Update(Game& game, float dt) void
        +IsThinking() bool
    }

    class VersusMatch {
        <<abstract>>
        #Game& left
        #Game right
        #Difficulty difficulty
        +Start(Difficulty) void
        +Update() void
        +TogglePause() void
        +SpeedLevelOf(const Game&)* int
        #ConfigureBoards()* void
        #UpdateRightBoard(float dt)* void
        -ExchangeGarbage() void
        -CheckResult() void
    }

    class AIMatch {
        -AIPlayer bot
        +Bot() const AIPlayer&
        #ConfigureBoards() void
        #UpdateRightBoard(float dt) void
    }

    class TwoPlayerMatch {
        -ControlScheme playerOne
        -ControlScheme playerTwo
        +SharedSpeedLevel() int
        +SpeedLevelOf(const Game&) int
        #ConfigureBoards() void
        #UpdateRightBoard(float dt) void
    }

    VersusMatch <|-- AIMatch
    VersusMatch <|-- TwoPlayerMatch
    VersusMatch o-- Game : left & right
    AIMatch *-- AIPlayer
    AIPlayer *-- TetrisAI
    TetrisAI ..> RotationSystem : shares SRS
    TwoPlayerMatch *-- ControlScheme

    %% ===== 4. ASSET & UI LAYER =====
    class AssetManager {
        -Font pixelFont
        -array~Texture2D, 8~ blockTiles
        -Texture2D ghostTile
        -array~Texture2D, 33~ sprites
        +AssetManager()
        +~AssetManager()
        +GetFont() const Font&
        +GetSprite(SpriteId) const Texture2D&
        +DrawEmptyCell(x, y, size) void
        +DrawBlockTile(id, x, y, size, tint) void
        +DrawGhostTile(id, x, y, size) void
        +DrawSprite(id, dest, tint) void
        +DrawSpriteButton(id, bounds, hover, pressed) void
        +DrawBoardFrame(x, y, w, h) void
        +DrawModalPanel(bounds) void
    }

    class UIManager {
        -Game& game
        -AssetManager& assets
        -ScoreStore& scores
        -unique_ptr~AIMatch~ aiMatch
        -unique_ptr~TwoPlayerMatch~ duoMatch
        -ScreenState state
        -WindowLayout activeLayout
        -float countdownRemaining
        +UIManager(Game&, AssetManager&, ScoreStore&)
        +Update() void
        +Draw() void
        +ShouldExit() bool
        -SyncWindowLayout() void
        -StartCountdown() void
        -DrawCountdown() void
    }

    UIManager o-- Game
    UIManager o-- AssetManager
    UIManager o-- ScoreStore
    UIManager *-- AIMatch
    UIManager *-- TwoPlayerMatch
    UIManager ..> PlayerProfile : load/save name
    Game ..> AssetManager : renders tiles
    Grid ..> AssetManager : renders board
    Block ..> AssetManager : renders piece
```

---

## 2. So sánh trực diện: Bản cũ (`update/OOP-for-game`) vs Bản mới (`main`)

### 2.1. So sánh sơ đồ lớp OOP (Cũ vs Mới)

Ở nhánh nền tảng **`update/OOP-for-game`** (commit `6c59a29`), toàn bộ chương trình chỉ gồm **5 lớp** và **`main.cpp` ôm trực tiếp vòng lặp vẽ UI**:

```mermaid
classDiagram
    class Position_Old["Position (bản cũ)"] {
        +int row
        +int col
    }
    class Block_Old["Block (bản cũ)"] {
        +int id
        +map~int, vector~Position~~ cells
        +Draw(offsetX, offsetY)
        +Move(row, col)
        +Rotate()
        +UndoRotation()
    }
    class Grid_Old["Grid (bản cũ)"] {
        +int grid[20][20]
        +Draw()
        +ClearFullRows() int
    }
    class Game_Old["Game (bản cũ)"] {
        +Grid grid
        +bool gameOver
        +int score
        +Music music
        +Draw()
        +HandleInput()
    }
    class MainCpp_Old["main.cpp (bản cũ)"] {
        <<procedural loop>>
        +LoadFontEx("monogram.ttf")
        +DrawRectangleRounded(...)
        +DrawTextEx("Score / Next / GAME OVER")
    }

    Block_Old <|-- SevenBlocks["7 lớp khối (hardcode 4 mảng cells[0..3])"]
    Block_Old o-- Position_Old
    Game_Old *-- Grid_Old
    Game_Old *-- Block_Old
    MainCpp_Old ..> Game_Old : gọi trực tiếp & tự vẽ UI
```

**4 điểm nâng cấp kiến trúc cốt lõi từ `update/OOP-for-game` lên `main`:**
1. **Tách biệt hoàn toàn Logic và Giao diện (Separation of Concerns):** `main.cpp` rút gọn còn đúng **43 dòng** (chỉ khởi tạo cửa sổ, tạo 4 đối tượng `AssetManager`, `Game`, `ScoreStore`, `UIManager` theo RAII và gọi `ui.Update()` / `ui.Draw()`). Toàn bộ 11 màn hình giao diện chuyển sang `UIManager`, toàn bộ đồ họa pixel chuyển sang `AssetManager`.
2. **Bổ sung tính Đa hình (Polymorphism) thực thụ:** Bản cũ mới chỉ có kế thừa đơn giản ở 7 lớp `Block`. Bản mới thêm lớp trừu tượng **`VersusMatch`** với các hàm thuần ảo (`ConfigureBoards() = 0`, `UpdateRightBoard(float dt) = 0`) và hàm ảo `SpeedLevelOf()`, cho phép `AIMatch` và `TwoPlayerMatch` tái sử dụng toàn bộ luật trọng lực, tạm dừng và trao đổi hàng rác.
3. **Chuẩn hóa toán học xoay khối & SRS dùng chung:** Thay vì chép tay 28 danh sách tọa độ trong `Blocks.cpp`, bản mới chỉ khai báo hình gốc `cells[0]` rồi sinh 3 trạng thái còn lại bằng **phép xoay ma trận** trong `Block::GenerateRotations(int boxSize)`. Đồng thời tách `RotationSystem::TryRotate()` và `Grid::CanPlace()` làm nguồn chân lý duy nhất cho cả người chơi và AI.
4. **Quản lý tài nguyên an toàn (RAII + Non-copyable):** `AssetManager`, `Game`, `VersusMatch` đều vô hiệu hóa copy constructor / copy assignment (`= delete`) và tự động giải phóng Texture/Font/Audio trong destructor.

---

### 2.2. Bảng so sánh chi tiết kiến trúc, gameplay và kỹ thuật

| Tiêu chí | Bản cũ (`update/OOP-for-game`) | Bản mới (`main` hiện tại) |
|---|---|---|
| **Quy mô mã nguồn** | 6 cặp file (`Position`, `Block`, `Blocks`, `Grid`, `Game`, `colors`, `main`) | **18 cặp file** `.h`/`.cpp`, chia 6 phân hệ độc lập |
| **Kích thước cửa sổ** | Cố định `500 × 620` / `700 × 620` px | **Động theo màn hình** (`WindowLayout`): `520×600` (Menu), `600×680` (Solo), `920×680` (Versus 2P/AI) |
| **Đồ họa & Asset** | Vẽ hình chữ nhật màu phẳng (`DrawRectangle`, `DrawRectangleRounded`), font `monogram.ttf` | **41 sprite Pixel Art** trong `Assets/sprites/` + **sprite sheet tia sét** `Effects/block_lightning_sprite_sheet.png`, font **`Press Start 2P`**, nền sao động (`BgParticle`) |
| **Cách định nghĩa khối** | Hardcode tay cả 4 mảng `cells[0..3]` cho từng khối trong `Blocks.cpp` | Chỉ khai báo `cells[0]`, tự sinh `cells[1..3]` bằng **phép xoay ma trận** `(r, c) -> (c, N - 1 - r)` trong `Block::GenerateRotations()` |
| **Hệ thống xoay khối** | Chỉ xoay 1 chiều CW, không wall kick (vướng tường thì hủy xoay) | **SRS 2 chiều (CW & CCW)** với bảng **5 vị trí wall kick** riêng cho khối `I` và nhóm `J/L/S/T/Z` (`RotationSystem`) |
| **Điều khiển & Cảm giác chơi** | Nhấn từng lần, không có Hard Drop, không Hold, không Ghost, chạm đáy khóa ngay | **DAS/ARR** giữ phím mượt, **Ghost Piece**, **Hold (`C`)**, **Hard Drop (`Space`)**, **Lock Delay 0,5s** (tối đa 15 lần gia hạn), **Countdown 3–2–1** trước khi vào ván, **đổi phím** 8 thao tác trong `Settings` |
| **Hệ thống tính điểm & Tốc độ** | 100 / 300 / 500 + Soft Drop, tốc độ rơi cố định `0.2s` | **1–4 hàng (Tetris 800đ) + T-Spin + Combo + Back-to-Back**, 3 độ khó (`Easy`/`Medium`/`Hard`), **tăng Level mỗi 5 hàng** (nhanh thêm `12%` mỗi level) |
| **Chế độ chơi** | Chỉ có 1 chế độ chơi đơn duy nhất | **3 chế độ hoàn chỉnh:** `SINGLE PLAYER`, `PLAY VS AI` (Heuristic Search 3 mức độ), `TWO PLAYERS` (chung 1 bàn phím + gửi hàng rác) |
| **Âm thanh** | 1 file `music.mp3` + 2 SFX (`rotate.mp3`, `clear.mp3`) | **2 bản nhạc nền CC0** (`crazy_chiptune.ogg`, `overworld_chiptune.ogg`) + **12 hiệu ứng SFX** (xoay, xóa hàng, đáp đất, tia sét, click menu, popup...) + chỉnh âm lượng độc lập |
| **Lưu dữ liệu bền vững** | Không lưu gì (tắt game là mất điểm) | Lưu **Hồ sơ người chơi** (`data/player.txt`), **Cài đặt** (`data/settings.txt`), **Top 10 High Scores** theo tên & lọc theo độ khó (`data/highscores.txt`) |

---

### 2.3. So sánh trực quan giao diện & đồ họa bằng hình ảnh

#### A. So sánh ảnh chụp cửa sổ game thật ở 2 phiên bản

| Bản cũ — nhánh `update/OOP-for-game` (`500 × 620` px) | Bản mới — nhánh `main` hiện tại: Chơi đơn (`600 × 680` px) |
|:---:|:---:|
| ![Cửa sổ bản cũ update/OOP-for-game](images/old_oop_gameplay.png) | ![Cửa sổ bản mới Solo Gameplay](images/new_main_solo.png) |
| *Nền xanh phẳng `darkBlue`, ô gạch vẽ bằng `DrawRectangle` đơn sắc, khung `Score`/`Next` bằng `DrawRectangleRounded`, font `monogram.ttf`. Chưa có Menu, Hold, Ghost Piece, Level, Pause hay Profile.* | *Giao diện Pixel Art hoàn chỉnh với khung sprite (`FrameBoard`, `FrameHold`, `FrameNext`, `FrameScore`), gạch có độ nổi 3D (`tile_*.png`), **Ghost Piece** nét đứt trùng màu khối, ô **HOLD**, **BEST / MEDIUM**, **LINES / LEVEL**, **PLAYER1** và nút **PAUSE**.* |

#### B. Các màn hình mở rộng chỉ có trên bản mới (`main` hiện tại)

| Màn hình Menu chính (`520 × 600` px — `PortraitMenu`) | Màn hình Đấu với máy AI (`920 × 680` px — `VersusArena`) |
|:---:|:---:|
| ![Menu chính bản mới](images/new_main_menu.png) | ![Chế độ Play vs AI bản mới](images/new_main_versus_ai.png) |
| *Sảnh chờ Arcade Retro với nền sao động, logo `TETRIS RETRO`, tên người chơi `PLAYER1`, `TOP SCORES`, 3 chế độ chơi (`SINGLE PLAYER`, `TWO PLAYERS`, `PLAY VS AI`), `SETTINGS`, `GUIDE` và hiệu ứng 4 góc ngoặc vàng khi chọn nút.* | *Cửa sổ tự mở rộng sang `920 × 680` với 2 bàn chơi song song (`YOU` bên trái vs `CPU MEDIUM` bên phải đang tự đặt khối bằng Heuristic Search), đầy đủ chỉ số `SENT` / `INCOMING` hàng rác.* |

#### C. Đối chiếu chi tiết từng thành phần đồ họa (Cũ vs Mới)

Ở bản cũ (`update/OOP-for-game`), game **không có bất kỳ tệp hình ảnh nào** — mọi thành phần từ ô gạch đến khung điểm đều vẽ bằng hàm hình học thô của Raylib (`DrawRectangle`, `DrawRectangleRounded`). Ở bản mới (`main`), toàn bộ thành phần được thay bằng **41 sprite Pixel Art** và **sprite sheet tia sét**:

| Thành phần | Bản cũ (`update/OOP-for-game`) | Bản mới (`main` — dùng Asset thật trong `Assets/sprites/`) |
|---|---|---|
| **Logo / Tiêu đề** | Chữ thuần bằng `DrawTextEx` | ![Title Tetris Retro](../Assets/sprites/title_tetris_retro.png) |
| **Ô gạch Tetromino** | `DrawRectangle` màu trơn phẳng | ![I](../Assets/sprites/tile_cyan.png) ![O](../Assets/sprites/tile_yellow.png) ![T](../Assets/sprites/tile_purple.png) ![S](../Assets/sprites/tile_green.png) ![Z](../Assets/sprites/tile_red.png) ![J](../Assets/sprites/tile_blue.png) ![L](../Assets/sprites/tile_orange.png) |
| **Ghost Piece (bóng dự đoán)** | *Chưa có* | ![Ghost Tile](../Assets/sprites/tile_ghost.png) *(phủ màu tint bán trong suốt theo màu khối hiện tại)* |
| **Khung bàn chơi & HUD** | Hình chữ nhật bo góc `lightBlue` | ![Frame Score](../Assets/sprites/frame_score.png) ![Frame Next](../Assets/sprites/frame_next.png) ![Frame Hold](../Assets/sprites/frame_hold.png) |
| **Nút chọn chế độ chơi** | *Chưa có* | ![1P](../Assets/sprites/btn_single_player.png) ![2P](../Assets/sprites/btn_two_players.png) ![AI](../Assets/sprites/btn_play_vs_ai.png) |
| **Màn Pause & Game Over** | Chỉ hiện chữ `"GAME OVER"` góc dưới | ![Pause](../Assets/sprites/title_pause.png) ![Game Over](../Assets/sprites/title_gameover.png) |
| **Hiệu ứng Hard Drop** | *Chưa có* | ![Lightning Sprite Sheet](../Effects/block_lightning_sprite_sheet.png) |

---

## 3. 12 bước xây dựng lõi game Tetris (đã cập nhật theo code `main`)

### Bước 1. Setup Game Loop (`src/main.cpp`)
- Khởi tạo cửa sổ ban đầu theo layout menu gọn `520 × 600` px với tiêu đề `"TETRIS RETRO v2.0 - SS004"`, tốc độ `60 FPS`, vô hiệu hóa phím thoát mặc định (`SetExitKey(KEY_NULL)`) để dùng `Esc` mở Pause/Back, và tự căn giữa cửa sổ trên màn hình hiện tại (`GetCurrentMonitor()`).
- Khởi tạo 4 thành phần chính trong khối scope `{ ... }` trước `CloseWindow()` để đảm bảo thứ tự hủy RAII an toàn (giải phóng Texture/Font/Audio trước khi đóng ngữ cảnh OpenGL):
  1. `AssetManager assets;`
  2. `Game game;`
  3. `ScoreStore scores;`
  4. `UIManager ui(game, assets, scores);`
- Vòng lặp chính chỉ còn 4 dòng: `ui.Update()` → `BeginDrawing()` → `ui.Draw()` → `EndDrawing()`.

### Bước 2. Creating the Grid (`src/Grid.h`, `src/Grid.cpp`, `src/colors.h`, `src/colors.cpp`)
- Kích thước lưới chuẩn `20 × 10` (`UI::GRID_ROWS = 20`, `UI::GRID_COLS = 10`), mỗi ô `30 × 30` px (`300 × 600` px).
- Giá trị từng ô trong `grid[20][10]`:
  - `0`: ô trống → vẽ bằng `assets->DrawEmptyCell(...)`.
  - `1..7`: ô thuộc 7 khối Tetromino → vẽ bằng `assets->DrawBlockTile(val, ...)`.
  - `8` (`UI::GARBAGE_CELL_ID`): **ô hàng rác** dùng trong chế độ đấu `VersusMatch` → vẽ khối xám đá `garbageGray` có viền nổi 3D pixel.
- Bổ sung 2 phương thức quan trọng so với bản cũ:
  - `Grid::CanPlace(const Block& block) const`: quy tắc kiểm tra vị trí hợp lệ duy nhất cho cả người chơi và AI (cho phép `row < 0` khi khối mới sinh ở mép trên).
  - `Grid::AddGarbageRows(int count, int holeCol)`: đẩy toàn bộ bảng lên `count` hàng và chèn hàng rác có 1 cột lỗ trống `holeCol`; trả về `false` nếu bị đẩy tràn đỉnh (thua).

### Bước 3. Creating the Blocks (`src/position.*`, `src/Block.*`, `src/Blocks.cpp`)
- **Cải tiến phép xoay ma trận (`Block::GenerateRotations(int boxSize)`):**
  - Thay vì khai báo thủ công cả 4 mảng tọa độ `cells[0..3]` như bản cũ, mỗi lớp con trong `src/Blocks.cpp` (`LBlock`, `JBlock`, `IBlock`, `SBlock`, `TBlock`, `ZBlock`) chỉ cần định nghĩa trạng thái gốc **`cells[0]`** rồi gọi `GenerateRotations(3)` (hoặc `GenerateRotations(4)` với `IBlock`; riêng `OBlock` đối xứng nên chỉ giữ `cells[0]`).
  - Hàm `GenerateRotations(int boxSize)` áp dụng phép xoay ma trận 90° theo chiều kim đồng hồ trên hộp vuông `boxSize × boxSize`:
    $$(r, c) \mapsto (c,\ \text{boxSize} - 1 - r)$$
  - Kết quả khớp chính xác 100% tọa độ chuẩn SRS của cả 7 khối, rút ngắn mã nguồn `src/Blocks.cpp` và tránh sai sót nhập tay.
- **Màu khối cập nhật (`src/colors.cpp`):** Khối `I` dùng màu `cyan = {30, 190, 255, 255}` tăng độ tương phản trên nền tối retro `#151826`.
- **Hàm vẽ căn giữa (`Block::DrawCentered`):** Tự tính bounding box của `cells[0]` để vẽ khối `Next` và `Hold` cân đối vào giữa khung sprite bất kể là khối `I` (4×1), `O` (2×2) hay khối 3×2.
- **Sinh khối 7-Bag (`Game::GetRandomBlock()`):** Rút ngẫu nhiên không hoàn lại bằng `std::mt19937` cho tới khi hết cả 7 khối rồi mới nạp lại túi mới.

### Bước 4. Move the Blocks & Input Handling (`src/Block.cpp`, `src/Game.cpp`)
- Hỗ trợ đọc phím linh hoạt qua `Settings` (khi chơi đơn / vs AI) hoặc `std::optional<ControlScheme>` (khi chơi 2 người chung bàn phím).
- **DAS / ARR (Delayed Auto Shift / Auto Repeat Rate):** Giữ phím Trái/Phải sẽ dịch ngay lập tức, trễ ban đầu `0,17s`, sau đó lặp đều mỗi `0,045s`. Giữ Xuống lặp mỗi `0,045s` và chỉ cộng `+1` điểm Soft Drop khi khối thực sự rơi thêm 1 hàng.
- **Hard Drop (`Game::HardDrop()`):** Đưa khối xuống vị trí thấp nhất hợp lệ ngay lập tức, cộng `+2` điểm mỗi hàng rơi, kích hoạt hiệu ứng tia sét và khóa khối.
- **Hold (`Game::HoldBlock()`):** Cất khối hiện tại vào ô Hold và lấy khối đang giữ (hoặc khối tiếp theo) ra vị trí sinh; chỉ được dùng 1 lần mỗi lượt trước khi khối khóa.
- **Lock Delay (`Game::UpdateLockDelay()`):** Khi khối chạm đáy, không khóa cứng ngay mà cho `0,5s` điều chỉnh (tối đa `15` lần gia hạn mỗi khi dịch/xoay thành công).

### Bước 5. Rotate the Blocks — Super Rotation System (`src/RotationSystem.h`, `src/RotationSystem.cpp`)
- Hỗ trợ xoay **hai chiều**: thuận chiều kim đồng hồ (`↑` / `Rotate`) và ngược chiều kim đồng hồ (`Z` / `RotateLeft`).
- Tách riêng lớp tiện ích `RotationSystem::TryRotate(Block& block, const Grid& grid, bool clockwise)`:
  - Thử lần lượt **5 độ dời Wall Kick** chuẩn SRS (bảng kick riêng cho khối `I` và nhóm `J/L/S/T/Z`).
  - Nếu tìm thấy vị trí hợp lệ qua `grid.CanPlace(block)` thì giữ nguyên vị trí mới và trả về `true`; nếu cả 5 đều thất bại thì hoàn tác về trạng thái cũ.
  - Được dùng chung bởi cả `Game::RotateBlock()` và `TetrisAI::EnumeratePlacements()`.

### Bước 6. Checking for Collisions (`src/Grid.cpp`, `src/Game.cpp`)
- Hợp nhất kiểm tra biên lưới (`IsCellOutside`) và kiểm tra đè gạch (`IsCellEmpty`, cho phép `row < 0`) vào `Grid::CanPlace(const Block& block)`.
- Kiểm tra va chạm đồng nhất giúp không xảy ra sai lệch giữa bóng Ghost Piece, người chơi thật và mô phỏng của AI.

### Bước 7. Check for Completed Rows (`src/Grid.cpp`, `src/Game.cpp`)
- Thuật toán quét 1 lượt từ dưới lên `O(R × C)` trong `Grid::ClearFullRows(&clearedRows)` vừa trả về số hàng xóa, vừa ghi lại danh sách chỉ số hàng để phát hiệu ứng chớp sáng.
- Khi đang trong chế độ đấu `VersusMatch`, số hàng xóa + T-Spin + Back-to-Back sẽ được quy đổi thành **hàng rác** (`ApplyGarbageAttack`) gửi sang bàn đối thủ qua `TakeOutgoingGarbage()` / `ReceiveGarbage()`.

### Bước 8. Game Over (`src/Game.cpp`, `src/UIManager.cpp`)
- Xảy ra khi khối mới sinh không đặt vừa (`!BlockFits()`) hoặc bị hàng rác đẩy tràn khỏi đỉnh lưới (`!AddGarbageRows(...)`).
- Ở chế độ chơi đơn: tự động lưu điểm vào `ScoreStore`, kiểm tra kỷ lục mới (`newRecordAchieved`) và hiện overlay `TitleGameOver` kèm các nút `RETRY` / `MENU`.
- Ở chế độ đấu 2 bàn: `VersusMatch::CheckResult()` xác định `LeftWins`, `RightWins` hoặc `Draw` và hiện bảng kết quả kèm thống kê thời gian, điểm, hàng rác đã gửi.

### Bước 9–10–11. UI, Advanced Scoring & Next/Hold (`src/Game.cpp`, `src/UIManager.cpp`)
- **Tính điểm nâng cao (`Game::AwardLockScore`):**
  - Xóa 1 / 2 / 3 / 4 hàng: `100` / `300` / `500` / `800` điểm (nhân theo hệ số cấp độ/bonus).
  - Phát hiện **T-Spin** (`Game::IsTSpin()`: khối `T`, thao tác cuối là xoay và ít nhất 3/4 góc quanh tâm bị chặn).
  - Tính **Combo** liên tiếp và thưởng **Back-to-Back** cho chuỗi Tetris / T-Spin.
- **Tốc độ theo độ khó & Level (`Game::DropIntervalFor`):**
  - Nhịp rơi cơ bản: `Easy = 0.45s`, `Medium = 0.25s`, `Hard = 0.10s`.
  - Cứ mỗi **5 hàng xóa** tăng 1 Level (`1 + linesCleared / 5`), nhịp rơi nhân `0.88` (nhanh thêm ~12% mỗi level), giới hạn nhanh nhất `0.05s`.

### Bước 12. Audio System (`src/Game.cpp`, `Sounds/`)
- Hỗ trợ **2 bản nhạc nền CC0** (`Sounds/crazy_chiptune.ogg` và `Sounds/overworld_chiptune.ogg`), chuyển đổi trực tiếp trong `Settings`.
- Đầy đủ SFX: `rotate.mp3`, `clear.mp3`, `block_land.wav`, `hard_drop_lightning.wav`, `menu_click.wav`, `menu_popup.ogg` và bộ âm thanh hướng dẫn (`tutorial_*.wav`).
- Tách âm lượng nhạc nền (`musicVolume`) và hiệu ứng (`sfxVolume`) độc lập; bàn phụ của AI/P2 khởi tạo `Game(false)` để không mở trùng thiết bị âm thanh.

---

## 4. Các tính năng mở rộng & kiến trúc mới trên `main`

### Bước 13: Hệ thống Quản lý & Vẽ Asset Pixel Art (`AssetManager`, `Assets/sprites/`, `Effects/`)

Đây là bước nâng cấp lớn nhất về mặt đồ họa so với bản cũ. Lớp **`AssetManager`** (`src/AssetManager.h`, `src/AssetManager.cpp`) chịu trách nhiệm nạp, quản lý vòng đời (RAII) và cung cấp API vẽ sắc nét cho toàn bộ **41 tệp sprite PNG** trong `Assets/sprites/` và font **`Font/PressStart2P-Regular.ttf`**.

#### Cơ chế vẽ kỹ thuật trong `AssetManager`
1. **Giữ sắc nét pixel tuyệt đối:** Mọi texture sau khi `LoadTexture()` đều được gán `SetTextureFilter(tex, TEXTURE_FILTER_POINT)` (lọc điểm gần nhất, không làm nhòe cạnh pixel) và làm tròn tọa độ đích bằng `std::floor(x)` trước khi gọi `DrawTexturePro`.
2. **An toàn khi thiếu file (Fallback):** Nếu một tệp PNG không tồn tại, `DrawBlockTile` tự động lùi về vẽ `DrawRectangleRec` bằng bảng màu `GetCellColors()`, đảm bảo game không bao giờ crash.
3. **Vẽ nút bấm tương tác (`DrawSpriteButton`):**
   - Khi nhấn (`pressed == true`): dịch toàn bộ nút xuống `2 px` (`drawRect.y += 2.0f`) tạo cảm giác lún phím arcade.
   - Khi di chuột hoặc đang chọn (`hoveredOrSelected == true`): phủ thêm một lượt vẽ sáng bằng `BLEND_ADDITIVE` (`{70, 70, 55, 255}`) và vẽ **4 góc ngoặc pixel màu vàng `ACCENT_GOLD`** bao quanh nút.
4. **Vẽ ô gạch & Ghost Piece (`DrawBlockTile`, `DrawGhostTile`):**
   - Ánh xạ trực tiếp `Block::id` (`1..7`) vào mảng `blockTiles[8]`.
   - Ô hàng rác (`id == 8`) được vẽ bằng khối xám `garbageGray` kèm viền sáng góc trên-trái và viền tối góc dưới-phải tạo hiệu ứng nổi 3D.
   - Ô Ghost Piece dùng chung 1 ảnh `tile_ghost.png` rồi phủ màu `tint` lấy từ `GetCellColors()[blockId]` với độ mờ `alpha = 215`.
5. **Hiệu ứng tia sét Hard Drop (`Game::Draw`):** Nạp `Effects/block_lightning_sprite_sheet.png`, chuyển sang thang độ xám trong bộ nhớ rồi tô màu theo `LightningColorMode` (theo màu khối / trắng / xám — đổi nhanh bằng phím `F4`), quét dọc theo cột thả trong `0,20s` kèm rung màn hình nhẹ.

#### Danh mục đầy đủ toàn bộ Asset hình ảnh đang dùng trong game

##### 1) 7 gạch Tetromino (`blockTiles[1..7]`) & Ô bóng dự đoán (`ghostTile`)

| `Block::id` | Khối | Tệp Asset (`Assets/sprites/`) | Hình ảnh thực tế |
|:---:|:---:|---|:---:|
| `1` | **LBlock** | `tile_orange.png` | ![tile_orange](../Assets/sprites/tile_orange.png) |
| `2` | **JBlock** | `tile_blue.png` | ![tile_blue](../Assets/sprites/tile_blue.png) |
| `3` | **IBlock** | `tile_cyan.png` | ![tile_cyan](../Assets/sprites/tile_cyan.png) |
| `4` | **OBlock** | `tile_yellow.png` | ![tile_yellow](../Assets/sprites/tile_yellow.png) |
| `5` | **SBlock** | `tile_green.png` | ![tile_green](../Assets/sprites/tile_green.png) |
| `6` | **TBlock** | `tile_purple.png` | ![tile_purple](../Assets/sprites/tile_purple.png) |
| `7` | **ZBlock** | `tile_red.png` | ![tile_red](../Assets/sprites/tile_red.png) |
| *Ghost* | **Ghost Piece** | `tile_ghost.png` | ![tile_ghost](../Assets/sprites/tile_ghost.png) |

##### 2) Tiêu đề màn hình (Titles)

| `SpriteId` | Tệp Asset | Hình ảnh thực tế |
|---|---|:---:|
| `TitleTetrisRetro` | `title_tetris_retro.png` | ![title_tetris_retro](../Assets/sprites/title_tetris_retro.png) |
| `TitlePause` | `title_pause.png` | ![title_pause](../Assets/sprites/title_pause.png) |
| `TitleGameOver` | `title_gameover.png` | ![title_gameover](../Assets/sprites/title_gameover.png) |

##### 3) Khung bàn chơi, khung HUD & khung hộp thoại (Frames & Panels)

| `SpriteId` | Vai trò vẽ trong `AssetManager` / `UIManager` | Tệp Asset | Hình ảnh thực tế |
|---|---|---|:---:|
| `FrameBoard` | Viền ngoài bàn chơi `20×10` (`DrawBoardFrame`, bezel `10px`) | `frame_board.png` | ![frame_board](../Assets/sprites/frame_board.png) |
| `FrameScore` | Khung hiển thị Score / Level / Lines / Best | `frame_score.png` | ![frame_score](../Assets/sprites/frame_score.png) |
| `FrameNext` | Khung xem trước khối tiếp theo (`Next`) | `frame_next.png` | ![frame_next](../Assets/sprites/frame_next.png) |
| `FrameHold` | Khung cất giữ khối (`Hold`) | `frame_hold.png` | ![frame_hold](../Assets/sprites/frame_hold.png) |
| `PanelModal` | Nền bảng bật lên (Pause, Game Over, Settings, Guide, Top Scores) | `panel_modal.png` | ![panel_modal](../Assets/sprites/panel_modal.png) |

##### 4) Hệ thống nút bấm Sprite (11 nút `Btn*`)

| `SpriteId` | Tệp Asset | Hình ảnh thực tế | `SpriteId` | Tệp Asset | Hình ảnh thực tế |
|---|---|:---:|---|---|:---:|
| `BtnSinglePlayer` | `btn_single_player.png` | ![btn_single_player](../Assets/sprites/btn_single_player.png) | `BtnEasy` | `btn_easy.png` | ![btn_easy](../Assets/sprites/btn_easy.png) |
| `BtnTwoPlayers` | `btn_two_players.png` | ![btn_two_players](../Assets/sprites/btn_two_players.png) | `BtnMedium` | `btn_medium.png` | ![btn_medium](../Assets/sprites/btn_medium.png) |
| `BtnPlayVsAI` | `btn_play_vs_ai.png` | ![btn_play_vs_ai](../Assets/sprites/btn_play_vs_ai.png) | `BtnHard` | `btn_hard.png` | ![btn_hard](../Assets/sprites/btn_hard.png) |
| `BtnSettings` | `btn_settings.png` | ![btn_settings](../Assets/sprites/btn_settings.png) | `BtnStart` | `btn_start.png` | ![btn_start](../Assets/sprites/btn_start.png) |
| `BtnGuide` | `btn_guide.png` | ![btn_guide](../Assets/sprites/btn_guide.png) | `BtnRetry` | `btn_retry.png` | ![btn_retry](../Assets/sprites/btn_retry.png) |
| `BtnPause` | `btn_pause.png` | ![btn_pause](../Assets/sprites/btn_pause.png) | | | |

##### 5) Biểu tượng chế độ chơi & Bộ icon điều hướng (14 icon)

| `SpriteId` | Tệp Asset | Hình ảnh | `SpriteId` | Tệp Asset | Hình ảnh |
|---|---|:---:|---|---|:---:|
| `ModeIcon1P` | `mode_icon_1p.png` | ![mode_icon_1p](../Assets/sprites/mode_icon_1p.png) | `IconBack` | `icon_back.png` | ![icon_back](../Assets/sprites/icon_back.png) |
| `ModeIcon2P` | `mode_icon_2p.png` | ![mode_icon_2p](../Assets/sprites/mode_icon_2p.png) | `IconNext` | `icon_next.png` | ![icon_next](../Assets/sprites/icon_next.png) |
| `ModeIconAI` | `mode_icon_ai.png` | ![mode_icon_ai](../Assets/sprites/mode_icon_ai.png) | `IconGear` | `icon_gear.png` | ![icon_gear](../Assets/sprites/icon_gear.png) |
| `IconPerson` | `icon_person.png` | ![icon_person](../Assets/sprites/icon_person.png) | `IconQuestion` | `icon_question.png` | ![icon_question](../Assets/sprites/icon_question.png) |
| `IconRobot` | `icon_robot.png` | ![icon_robot](../Assets/sprites/icon_robot.png) | `IconHeart` | `icon_heart.png` | ![icon_heart](../Assets/sprites/icon_heart.png) |
| `IconStarGold` | `icon_star_gold.png` | ![icon_star_gold](../Assets/sprites/icon_star_gold.png) | `IconArrowLeft` | `icon_arrow_left.png` | ![icon_arrow_left](../Assets/sprites/icon_arrow_left.png) |
| `IconStarOrange` | `icon_star_orange.png` | ![icon_star_orange](../Assets/sprites/icon_star_orange.png) | `IconArrowRight` | `icon_arrow_right.png` | ![icon_arrow_right](../Assets/sprites/icon_arrow_right.png) |

##### 6) Hiệu ứng hoạt ảnh Sprite Sheet (`Effects/`)

| Hiệu ứng | Tệp Asset | Hình ảnh thực tế |
|---|---|:---:|
| **Tia sét Hard Drop** | `Effects/block_lightning_sprite_sheet.png` | ![block_lightning_sprite_sheet](../Effects/block_lightning_sprite_sheet.png) |

---

### Bước 14: Quản lý Giao diện Đa màn hình, Cửa sổ Động & Countdown (`UIManager`, `UIConstants`)

`UIManager` vận hành như một **máy trạng thái hữu hạn (Finite State Machine)** với 11 màn hình (`ScreenState`) và tự động đổi kích thước + căn giữa cửa sổ qua `SyncWindowLayout()`:
- **`PortraitMenu` (`520 × 600`):** `MainMenu`, `SoloDifficulty`, `Settings`, `Guide`, `HighScores`, `TwoPlayersIntro`.
- **`SoloGame` (`600 × 680`):** `Playing`, `Paused`, `GameOver` (bàn chơi ở giữa `x = 150`, cột Hold bên trái, cột Score/Next bên phải).
- **`VersusArena` (`920 × 680`):** `PlayVsAI`, `TwoPlayers` (2 bàn chơi đặt song song tại `x = 150` và `x = 476`, 2 cột `VersusSideHud` hai bên).
- **Countdown trước khi vào ván (`StartCountdown` / `UpdateCountdown` / `DrawCountdown`):** Khi bắt đầu ván mới, game đếm ngược `3.5s` (`3 → 2 → 1 → GO!`) hiển thị giữa bảng trước khi trọng lực bắt đầu kéo khối xuống, giúp người chơi kịp chuẩn bị tay.

```mermaid
stateDiagram-v2
    [*] --> MainMenu
    MainMenu --> SoloDifficulty : Chọn 1P / Play vs AI
    MainMenu --> TwoPlayersIntro : Chọn 2 Players
    MainMenu --> Settings : Chọn Settings
    MainMenu --> Guide : Chọn Guide
    MainMenu --> HighScores : Chọn Top Scores

    SoloDifficulty --> Playing : Bắt đầu 1P (Countdown)
    SoloDifficulty --> PlayVsAI : Bắt đầu đấu AI
    TwoPlayersIntro --> TwoPlayers : Bắt đầu 2P

    Playing --> Paused : Nhấn Pause / Esc
    Paused --> Playing : Resume
    Paused --> Settings : Mở Settings từ Pause
    Playing --> GameOver : Tràn đỉnh lưới
    GameOver --> Playing : Retry
    GameOver --> MainMenu : Về Menu

    PlayVsAI --> MainMenu : Thoát trận
    TwoPlayers --> MainMenu : Thoát trận
    Settings --> MainMenu : Back (từ Menu)
    Settings --> Paused : Back (từ Pause)
    Guide --> MainMenu : Back
    HighScores --> MainMenu : Back
```

---

### Bước 15: Hồ sơ Người chơi, Cài đặt, Phím điều khiển & Bảng xếp hạng

- **`PlayerProfile` (`src/PlayerProfile.*`):** Nhập và chuẩn hóa tên người chơi ngay ở màn hình chính, lưu vào `data/player.txt`.
- **`Settings` (`src/Settings.*`):** Lưu cấu hình vào `data/settings.txt`, gồm bật/tắt & thanh kéo âm lượng nhạc/SFX, chọn 1 trong 2 bản nhạc nền, bật/tắt rung hình, và **đổi phím (Key Rebinding)** cho toàn bộ 8 thao tác (`Left`, `Right`, `Down`, `Rotate`, `Drop`, `Hold`, `Pause`, `RotateLeft`) có kiểm tra trùng phím.
- **`ControlScheme` (`src/ControlScheme.*`):** Tách bộ phím riêng cho từng bàn trong chế độ 2 người (`VersusPlayerOne`: cụm phím mũi tên + `Command/Ctrl` để Hard Drop; `VersusPlayerTwo`: `A/D/S` + `W` xoay + `Space` Hard Drop).
- **`ScoreStore` (`src/ScoreStore.*`):** Lưu bảng xếp hạng điểm dương kèm tên người chơi, số hàng xóa, độ khó và mốc thời gian vào `data/highscores.txt`; hỗ trợ lọc Top 10 theo `ALL / EASY / MED / HARD` và tra điểm cao nhất theo từng tên (`BestFor`).

---

### Bước 16: Kiến trúc Đấu hai bàn (Polymorphism) & Trí tuệ nhân tạo (AI Heuristic Search)

- **Lớp trừu tượng `VersusMatch` (`src/VersusMatch.*`):**
  - Sở hữu 2 bàn chơi độc lập (`Game& left` dùng audio chính và `Game right{false}` không mở audio phụ).
  - Xử lý trọn vẹn phần dùng chung: trọng lực từng bàn, lock delay, trao đổi hàng rác hai chiều (`ExchangeGarbage`), đếm giờ, tạm dừng và xét thắng/thua (`CheckResult`).
  - Hai lớp con chỉ cần ghi đè cách điều khiển:
    - **`AIMatch`:** Bàn trái là người chơi, bàn phải do `AIPlayer` điều khiển.
    - **`TwoPlayerMatch`:** Cả 2 bàn là người chơi với 2 `ControlScheme` riêng, tốc độ rơi dùng chung `SharedSpeedLevel()` (bằng level cao nhất của 2 người).
- **Trí tuệ nhân tạo (`TetrisAI` & `AIPlayer`):**
  - **`TetrisAI` ("Bộ não"):** Duyệt mọi vị trí đặt hợp lệ (`EnumeratePlacements`) bằng đúng `RotationSystem` + `Grid::CanPlace`, thả thử xuống đáy (`DropAndLock`) và chấm điểm bảng theo hàm **Heuristic 4 đặc trưng** (bộ trọng số chuẩn từ giải thuật di truyền):
    $$\text{Score} = -0.510066 \cdot \text{AggregateHeight} + 0.760666 \cdot \text{CompleteLines} - 0.356630 \cdot \text{Holes} - 0.184483 \cdot \text{Bumpiness}$$
    - `EASY`: Xét 1 khối + cộng nhiễu ngẫu nhiên để tạo sai số tự nhiên.
    - `MEDIUM`: Xét 1 khối (Greedy) chọn nước có điểm heuristic cao nhất.
    - `HARD`: **2-ply Lookahead** — xét kết hợp cả khối hiện tại lẫn khối `Next` (`BestFollowUpScore`).
  - **`AIPlayer` ("Đôi tay"):** Nhận mục tiêu `(targetRotation, targetColumn)` rồi từng bước gọi đúng các hàm công khai của `Game` (`RotateBlock`, `MoveBlockLeft/Right`, `MoveBlockDown`, `HardDrop`) theo nhịp độ từng độ khó (`AIProfile`), có cơ chế tự lập kế hoạch lại (`MAX_REPLANS = 2`) nếu bị hàng rác hoặc trọng lực làm lệch.

---

## 5. Tổng kết 4 trụ cột OOP đã áp dụng trong phiên bản `main`

1. **Tính Đóng gói (Encapsulation):** Mọi trạng thái nội bộ (mảng tọa độ, biến đếm lock delay, âm thanh, texture GPU, trọng số AI, danh sách điểm) đều ẩn trong `private`/`protected` và chỉ thao tác qua giao diện công khai có kiểm soát; các lớp nắm tài nguyên GPU/Audio áp dụng **RAII** và cấm copy (`= delete`).
2. **Tính Kế thừa (Inheritance):**
   - 7 lớp khối (`LBlock`, `JBlock`, `IBlock`, `OBlock`, `SBlock`, `TBlock`, `ZBlock`) kế thừa từ `Block`, dùng chung hàm xoay ma trận `GenerateRotations()` và hàm vẽ `Draw()` / `DrawCentered()`.
   - `AIMatch` và `TwoPlayerMatch` kế thừa từ `VersusMatch`.
3. **Tính Đa hình (Polymorphism):** `UIManager` giữ con trỏ đa hình `VersusMatch* ActiveMatch()` để cập nhật, tạm dừng và vẽ màn hình đấu 2 bàn đồng nhất; các phương thức ảo (`ConfigureBoards()`, `UpdateRightBoard()`, `SpeedLevelOf()`) tự động điều phối hành vi khác nhau giữa chế độ đấu AI và chế độ 2 người.
4. **Tính Trừu tượng & Module hóa (Abstraction & Modularity):** Chia tách rạch ròi 6 tầng chức năng (Hình học → Luật game → Đấu 2 bàn & AI → Dữ liệu → Asset → UI), cho phép thêm chế độ chơi, thay đổi bộ sprite hoặc tinh chỉnh thuật toán AI mà không ảnh hưởng lẫn nhau.
