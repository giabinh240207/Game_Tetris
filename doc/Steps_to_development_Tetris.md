# Steps to Development Tetris (OOP C++ & Raylib)

Tài liệu này mô tả chi tiết 12 bước xây dựng game Tetris theo kiến trúc **Lập trình hướng đối tượng (OOP)** bằng ngôn ngữ **C++17** và thư viện đồ họa/âm thanh **Raylib**, đối chiếu trực tiếp với các lớp và phương thức trong thư mục `src/`.

---

## Tổng quan kiến trúc lớp OOP (`src/`)

```mermaid
classDiagram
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
        +Draw(int offSetX, int offSetY) void
        +Move(int row, int col) void
        +GetCellPosition() vector~Position~
        +Rotate() void
        +UndoRotation() void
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
        +int grid[20][20]
        -int numRows
        -int numColumns
        -int cellSize
        -vector~Color~ colors
        +Grid()
        +Initialize() void
        +Draw() void
        +IsCellOutside(int row, int column) bool
        +IsCellEmpty(int row, int column) bool
        +ClearFullRows(clearedRows) int
        +getCellSize() int
        -IsRowFull(int row) bool
        -ClearRow(int row) void
        -MoveRowDown(int row, int numRows) void
    }

    class Game {
        +Grid grid
        +bool gameOver
        +int score
        +Music music
        -vector~Block~ blocks
        -Block currentBlock
        -Block nextBlock
        -Sound rotateSound
        -Sound clearSound
        +Game()
        +~Game()
        +GetRandomBlock() Block
        +GetAllBlocks() vector~Block~
        +Draw() void
        +HandleInput() void
        +MoveBlockLeft() void
        +MoveBlockRight() void
        +MoveBlockDown() bool
        -RotateBlock() void
        -IsBlockOutSide() bool
        -LockBlock() void
        -BlockFits() bool
        -Reset() void
        -UpdateScore(int LineClear, int moveBlockDown) void
    }

    Game *-- Grid
    Game *-- Block
```

---

## 1. Setup Game Loop (`src/main.cpp`)

### Khởi tạo & Định nghĩa (`Definitions`)
- Khởi tạo cửa sổ game với kích thước `700 × 620` px và tốc độ khung hình mục tiêu `SetTargetFPS(60)`.
- Nạp font chữ pixel `Font/monogram.ttf` qua `LoadFontEx("Font/monogram.ttf", 64, 0, 0)`.
- Khởi tạo đối tượng điều phối chính `Game game = Game();`.
- Hiển thị sảnh chờ bằng `DrawStartMenu(font)`; `Enter` bắt đầu ván và tiếp tục nhạc nền, `Esc` thoát. Nhịp rơi chưa chạy khi ở sảnh chờ.
- Định nghĩa hàm `EventTriggered(double interval)` sử dụng `GetTime()` và biến `lastUpdateTime` để kích hoạt rơi khối tự động theo `Game::GetDropInterval()` mà không làm đóng băng vòng lặp vẽ 60 FPS.

### Vòng lặp chính (`Game loop`)
Trong `while (WindowShouldClose() == false)`, nếu còn ở sảnh chờ thì vẽ menu và bỏ qua cập nhật gameplay. Sau khi bắt đầu, thực hiện tuần tự 3 pha mỗi frame:
1. **Cập nhật âm thanh & nhận phím:** `UpdateMusicStream(game.music)` và `game.HandleInput()`.
2. **Cập nhật trạng thái theo thời gian:** Nếu `EventTriggered(INITIAL_DROP_INTERVAL)` trả về `true` và game không tạm dừng → gọi `game.MoveBlockDown()`.
3. **Vẽ khung hình:** `BeginDrawing()` → tô nền `ClearBackground(darkBlue)` → vẽ giao diện `Score`, `Next`, `GAME OVER` → gọi `game.Draw()` → `EndDrawing()`.
- Khi thoát vòng lặp: gọi `CloseWindow()` (và destructor `~Game()` tự động giải phóng tài nguyên âm thanh).

---

## 2. Creating the Grid (`src/Grid.h`, `src/Grid.cpp`, `src/colors.h`, `src/colors.cpp`)

- **Kích thước vùng chơi:** `numRows = 20`, `numColumns = 10`, kích thước mỗi ô `cellSize = 30` px (`300 × 600` px).
- **Biểu diễn dữ liệu:** Mảng 2 chiều `grid` lưu số nguyên `0..7`:
  - `0`: ô trống (màu `darkGrey`).
  - `1..7`: ô đã bị khóa bởi một trong 7 khối Tetromino, ánh xạ tới màu tương ứng qua `GetCellColors()`.
- **Các phương thức chính:**
  - `Grid::Initialize()`: Đặt toàn bộ `20 × 10` ô về `0`.
  - `Grid::Draw()`: Duyệt từng ô `(row, col)`, lấy `cellValue = grid[row][col]` và vẽ hình vuông kích thước `(cellSize - 1) × (cellSize - 1)` tại tọa độ `(col * cellSize + 11, row * cellSize + 11)` để tạo đường rãnh 1 px giữa các ô.
  - `Grid::getCellSize()`: Trả về `cellSize` phục vụ tính toán vùng cắt `BeginScissorMode` bên ngoài.

---

## 3. Creating the Blocks (`src/position.*`, `src/Block.*`, `src/Blocks.cpp`)

- **Lớp `Position`:** Đóng gói tọa độ lưới `(row, col)` cho từng ô vuông nhỏ tạo nên khối.
- **Lớp cơ sở `Block`:**
  - Lưu mã định danh `id` (`1..7`), bảng trạng thái xoay `map<int, vector<Position>> cells` (mỗi khóa `0..3` chứa danh sách 4 ô trong ma trận cục bộ `4×4` hoặc `2×2`), trạng thái hiện tại `rotationState`, và độ dời vị trí `rowOffset`, `colOffset`.
  - `Block::GetCellPosition()`: Cộng `(rowOffset, colOffset)` vào từng `Position` của trạng thái xoay hiện tại để ra tọa độ thực tế trên lưới `Grid`.
  - `Block::Draw(offsetX, offsetY)`: Vẽ 4 ô của khối với màu `colors[id]` theo tọa độ màn hình `item.col * cellSize + offsetX`, `item.row * cellSize + offsetY`.
- **Áp dụng Kế thừa (Inheritance):** 7 lớp `LBlock` (`id=1`), `JBlock` (`id=2`), `IBlock` (`id=3`), `OBlock` (`id=4`), `SBlock` (`id=5`), `TBlock` (`id=6`), `ZBlock` (`id=7`) trong `src/Blocks.cpp` đều kế thừa từ `Block`, chỉ cần khai báo hình dạng qua `cells[0..3]` và vị trí xuất phát ban đầu bằng `Move(...)` (ví dụ `IBlock` dùng `Move(-1, 3)`, `OBlock` dùng `Move(0, 4)`, các khối khác `Move(0, 3)`).
- **Sinh khối ngẫu nhiên 7-Bag (`Game::GetRandomBlock()`):** Dùng `std::mt19937` kết hợp `std::random_device` rút ngẫu nhiên từng khối trong túi `blocks` và xóa khỏi túi cho đến khi hết 7 khối mới nạp lại bằng `GetAllBlocks()`.

---

## 4. Move the Blocks (`src/Block.cpp`, `src/Game.cpp`)

- **Cơ chế dịch chuyển:** `Block::Move(int row, int col)` cộng dồn vào `rowOffset` và `colOffset`.
- **Xử lý đầu vào (`Game::HandleInput()`):** Hỗ trợ cả cụm phím mũi tên và `WASD`:
  - `KEY_LEFT` / `KEY_A` → `MoveBlockLeft()` (`Move(0, -1)`)
  - `KEY_RIGHT` / `KEY_D` → `MoveBlockRight()` (`Move(0, 1)`)
  - `KEY_DOWN` / `KEY_S` → `MoveBlockDown()` (`Move(1, 0)`); chỉ cộng điểm Soft Drop `UpdateScore(0, 1)` khi hàm trả về `true`.
  - `KEY_SPACE` → `HardDrop()`: đưa khối xuống vị trí thấp nhất hợp lệ, cộng `+2` điểm cho mỗi hàng rơi rồi khóa khối.
  - `KEY_P` / `KEY_F1` → tạm dừng hoặc tiếp tục; khi tạm dừng không xử lý các phím di chuyển/xoay/rơi.
- **Mẫu di chuyển an toàn (Try-and-Rollback):** Mỗi hàm `MoveBlock*()` di chuyển thử 1 bước; nếu chạm biên hoặc đè ô đã có gạch (`IsBlockOutSide() || !BlockFits()`), lập tức dịch ngược lại để hủy bước đi không hợp lệ. Riêng `MoveBlockDown()` khi chạm đáy sẽ gọi `LockBlock()` để cố định khối xuống lưới và trả về `false`; chỉ trả về `true` khi khối thực sự rơi thêm một hàng.

---

## 5. Rotate the Blocks (`src/Block.cpp`, `src/Game.cpp`)

- **`Block::Rotate()`:** Tăng `rotationState` thêm `1`; nếu `rotationState == (int)cells.size()` thì quay vòng về `0` (nhờ dùng `cells.size()`, `OBlock` với 1 trạng thái sẽ luôn giữ nguyên `0`, các khối còn lại xoay vòng 4 hướng).
- **`Block::UndoRotation()`:** Giảm `rotationState` đi `1`; nếu âm (`-1`) thì quay về `cells.size() - 1`.
- **`Game::RotateBlock()`:** Nếu chưa `gameOver` và chưa tạm dừng, gọi `currentBlock.Rotate()`. Nếu vị trí sau xoay bị tràn lưới hoặc đè lên ô đã có khối (`IsBlockOutSide() || !BlockFits()`), gọi `UndoRotation()` để hoàn tác; nếu hợp lệ thì phát hiệu ứng `PlaySound(rotateSound)`.

---

## 6. Checking for Collisions (`src/Grid.cpp`, `src/Game.cpp`)

Kiểm tra va chạm được tách thành hai điều kiện độc lập:

1. **Va chạm biên lưới (`Grid::IsCellOutside` & `Game::IsBlockOutSide`):**
   - `Grid::IsCellOutside(row, col)` trả về `false` khi và chỉ khi `0 <= row < 20` và `0 <= col < 10`, ngược lại trả về `true`.
   - `Game::IsBlockOutSide()` duyệt cả 4 ô từ `currentBlock.GetCellPosition()`, chỉ cần 1 ô ra ngoài biên là coi như va chạm biên.
2. **Va chạm với các khối đã khóa (`Grid::IsCellEmpty` & `Game::BlockFits`):**
   - `Grid::IsCellEmpty(row, col)` kiểm tra `if (row < 0) return true;` trước để tránh truy cập ngoài mảng khi khối mới vừa sinh ở phía trên lưới (như `IBlock` khởi tạo với `rowOffset = -1`), sau đó trả về `grid[row][col] == 0`.
   - `Game::BlockFits()` trả về `false` nếu bất kỳ ô nào của `currentBlock` rơi vào ô đã có giá trị khác `0`.

## 7. Check for Completed Rows (`src/Grid.cpp`, `src/Game.cpp`)

Khi một khối chạm đáy trong `Game::LockBlock()`:
1. Ghi giá trị `currentBlock.id` vào từng ô tương ứng của `grid.grid[item.row][item.col]`.
2. Gọi `int LineClear = grid.ClearFullRows(&clearedRows);` để nhận cả số hàng và vị trí các hàng vừa xóa.
3. **Thuật toán quét 1 lượt từ dưới lên (`O(R × C)`):**
   - `Grid::ClearFullRows()` khởi tạo `completed = 0` và duyệt từ hàng dưới cùng (`row = numRows - 1`) lên tới hàng đỉnh (`row = 0`):
     - Nếu `IsRowFull(row)` đúng (tất cả 10 cột đều khác `0`) → gọi `ClearRow(row)` đặt hàng về `0` và tăng `completed++`.
     - Ngược lại, nếu hàng chưa đầy nhưng trước đó đã xóa ít nhất 1 hàng (`completed > 0`) → gọi `MoveRowDown(row, completed)` để dời toàn bộ hàng `row` xuống hàng `row + completed` và xóa sạch hàng `row`.
4. Nếu `LineClear > 0`, `Game::LockBlock()` gọi `UpdateScore(LineClear, 0)`, lưu điểm vừa nhận và các hàng xóa để vẽ hiệu ứng, rồi phát `PlaySound(clearSound)`.

---

## 8. Game Over (`src/Game.cpp`, `src/main.cpp`)

- **Điều kiện kết thúc ván:** Trong `Game::LockBlock()`, sau khi chuyển `currentBlock = nextBlock`, game kiểm tra `if (BlockFits() == false)`. Nếu khối mới vừa xuất hiện đã bị chồng lấp lên gạch cũ trên đỉnh bảng:
  - Gán `gameOver = true`.
  - Đẩy `currentBlock` lên từng dòng (`while (BlockFits() == false) currentBlock.Move(-1, 0);`) để không vẽ đè lên khối đã khóa, đồng thời kết hợp `BeginScissorMode(GRID_X, GRID_Y, 10 * cellSize, 20 * cellSize)` trong `Game::Draw()` để phần khối nhô ra ngoài viền trên bị cắt gọn gàng.
- **Hiển thị & Chơi lại:**
- `main.cpp` hiện menu Game Over với icon Retry, Sound, Shake và Menu khi `game.gameOver == true`; `Enter` vẫn chơi lại, `F2` vẫn về sảnh chờ.
  - Trong `Game::HandleInput()`, khi `gameOver && IsKeyPressed(KEY_ENTER)` → đặt `gameOver = false` và gọi `Reset()` để khởi tạo lại bảng chơi, túi khối mới, `currentBlock` / `nextBlock` và đặt lại `score = 0`.

---

## 9. Create User Interface (`src/main.cpp`, `src/Game.cpp`, `src/colors.cpp`)

- **Cửa sổ & Tông màu:** Kích thước `700 × 620` px, nền `darkBlue` (`{44, 44, 127, 255}`), các khung bảng phụ tô màu `lightBlue` (`{59, 85, 162, 255}`) bằng `DrawRectangleRounded(..., 0.3, 6, lightBlue)`.
- **Sảnh chờ:** `DrawStartMenu()` hiển thị tên game và hướng dẫn phím; game chỉ bắt đầu khi nhấn `Enter`.
- **Bố cục màn hình:**
  - **Bên trái (`11, 11`, rộng `300 × 600`):** Khu vực lưới chơi `20 × 10` và khối đang rơi, bảo vệ viền bằng `BeginScissorMode`.
  - **Bên phải (`x = 320`):**
    - Nhãn `"Score"` ở `{355, 15}` và khung điểm `{320, 55, 170, 60}`.
    - Nhãn `"Next"` ở `{370, 175}` và khung xem trước khối tiếp theo `{320, 215, 170, 180}`.
    - Thông báo `"GAME OVER"` ở `{320, 450}` khi thua.
    - `Esc`/`P`/`F1` mở menu Pause với icon Play, Retry, Sound, Shake và Menu. Trong lúc chơi không hiện Retry/Sound; icon Sound/Shake có gạch chéo khi tắt.
- **Hiệu ứng xóa hàng:** `Game::Draw()` chớp sáng các hàng vừa xóa trong `0.45s`, đồng thời hiện điểm cộng trong `0.85s`.
- **Font chữ:** Dùng `Font/monogram.ttf` (`size = 38`, `spacing = 2`) giúp đồng bộ phong cách pixel retro.

---

## 10. Add Score (`src/Game.cpp`, `src/main.cpp`)

- **Cộng điểm (`Game::UpdateScore(int LineClear, int moveBlockDown)`):**
  - Xóa 1 hàng: `+100` điểm
  - Xóa 2 hàng: `+300` điểm
  - Xóa 3 hàng: `+500` điểm
  - Xóa 4 hàng (Tetris): `+800` điểm
  - Nhấn xuống nhanh (`↓` / `S`): `+1` điểm mỗi hàng thực sự rơi (`UpdateScore(0, 1)`).
  - Hard Drop (`Space`): `+2` điểm mỗi hàng rơi.
- **Căn giữa văn bản động:** Trong `main.cpp`, chuyển `game.score` sang `std::string`, dùng `MeasureTextEx(font, scoreText.c_str(), 38, 2)` để tính bề rộng chuỗi và căn giữa vào khung `Score` theo công thức `x = 320 + (170 - textSize.x) / 2`.

---

## 11. Add Next Blocks (`src/Game.h`, `src/Game.cpp`)

- Lưu thuộc tính `Block nextBlock;` trong `Game`, khởi tạo sẵn ngay trong constructor `Game::Game()` và luân chuyển mỗi khi khóa khối (`currentBlock = nextBlock; nextBlock = GetRandomBlock();`).
- Trong `Game::Draw()`, do mỗi loại khối có vị trí `colOffset`/`rowOffset` và kích thước khác nhau nên `nextBlock` được vẽ với độ dời tùy chỉnh để căn giữa khung `{320, 215, 170, 180}`:
  - `IBlock` (`id == 3`): `nextBlock.Draw(255, 290)`
  - `OBlock` (`id == 4`): `nextBlock.Draw(255, 280)`
  - Các khối `3×2` khác (`L, J, S, T, Z`): `nextBlock.Draw(270, 270)`

---

## 12. Add Sounds (`src/Game.h`, `src/Game.cpp`, `src/main.cpp`, `Sounds/`)

- **Tài nguyên âm thanh:**
  - `Sounds/crazy_chiptune.ogg` hoặc `Sounds/overworld_chiptune.ogg`: nhạc nền CC0 chọn trong Settings.
  - `Sounds/rotate.mp3`: hiệu ứng khi xoay khối thành công trong `Game::RotateBlock()`.
  - `Sounds/clear.mp3`: hiệu ứng khi xóa được ít nhất 1 hàng trong `Game::LockBlock()`.
- **Quản lý vòng đời theo RAII:**
  - Trong `Game::Game()`: gọi `InitAudioDevice()`, nạp `LoadMusicStream` / `LoadSound` và chạy `PlayMusicStream(music)`.
  - Trong vòng lặp `main.cpp`: gọi `UpdateMusicStream(game.music)` ở mỗi frame để giữ luồng nhạc nền chạy liên tục.
  - Trong `Game::~Game()`: giải phóng đầy đủ `UnloadMusicStream`, `UnloadSound(rotateSound)`, `UnloadSound(clearSound)` và đóng thiết bị `CloseAudioDevice()`.

---

## Tổng kết nguyên lý OOP đã áp dụng

- **Tính đóng gói (Encapsulation):** Dữ liệu nội bộ như ma trận `cells`, `rotationState`, `rowOffset`, `colOffset` trong `Block`, các hàm kiểm tra/xóa hàng (`IsRowFull`, `ClearRow`, `MoveRowDown`) trong `Grid`, và logic điều khiển/va chạm/âm thanh trong `Game` đều được đặt `private`, chỉ mở giao diện công khai cần thiết (`public`).
- **Tính kế thừa (Inheritance):** 7 loại khối (`LBlock`, `JBlock`, `IBlock`, `OBlock`, `SBlock`, `TBlock`, `ZBlock`) kế thừa toàn bộ logic vẽ, di chuyển, xoay và lấy tọa độ từ lớp cha `Block`, giúp tránh lặp code và dễ mở rộng thêm hình dạng khối mới.
- **Tính trừu tượng & Module hóa (Abstraction & Modularity):** Tách rõ trách nhiệm từng lớp (`Position` cho tọa độ, `Grid` cho bàn cờ, `Block` cho mảnh ghép, `Game` cho luật chơi & âm thanh, `main.cpp` cho vòng lặp cửa sổ), thuận lợi để nhân bản hoặc nâng cấp thành chế độ 2 người chơi / đấu với AI.

## Bổ sung: độ khó, Level, âm thanh và điểm cao

- Sảnh chờ chọn Easy/Normal/Hard bằng chuột hoặc `←`/`→`/`1`/`2`/`3`; bấm `START`/`Enter` để bắt đầu, `MENU`/`F2` để trở về sảnh chờ. Tốc độ khởi đầu lần lượt `0.7/0.5/0.3s` mỗi hàng.
- `Game` đếm số hàng xóa; cứ 10 hàng tăng một Level. Nhịp rơi = `max(0.08, base * 0.85^(Level-1))` giây/hàng. Chơi lại giữ độ khó, đặt lại số hàng.
- Nút `SOUND` tại sảnh chờ, icon loa trong menu Pause hoặc `M`/`F3` dùng `SetMasterVolume` để bật/tắt toàn bộ âm thanh. Icon Shake bật/tắt rung hình ngắn sau Hard Drop hoặc xóa hàng; đây là hiệu ứng hình ảnh, không phải rung thiết bị.
- `ScoreStore` lưu Top 10 ván điểm dương vào `data/highscores.txt` khi Game Over. File gồm điểm, số hàng, mã độ khó và thời điểm. Trong ván chỉ có vương miện và điểm cao; màn `HIGHSCORES` ở menu hiển thị Top 10 và có nút quay lại. File dữ liệu người chơi được bỏ qua bởi Git.
- **Quản lý tài nguyên (RAII):** Khởi tạo và thu hồi tài nguyên âm thanh Raylib gắn trực tiếp với constructor `Game()` và destructor `~Game()`.


## Bổ sung gameplay trên nhánh `codex/ghost-hold-wall-kick-repeat`

- Ghost Piece dùng bản sao của khối hiện tại và kiểm tra va chạm như Hard Drop; chỉ vẽ viền mờ, không thay đổi trạng thái bàn.
- Hard Drop ghi lại vị trí trước khi khóa khối; asset `Effects/block_lightning_sprite_sheet.png` được nạp, chuyển sang thang xám trong bộ nhớ rồi tô theo màu khối khi vẽ để quét xuống điểm Ghost Piece trong 0,20 giây. Bấm ô `FX` hoặc `F4` đổi màu thử giữa màu khối, trắng và xám. Trong 0,24 giây các ô đáp chớp trắng → xanh → cam cùng lúc rung hình. Xóa hàng cũng dùng chuỗi chớp trên hàng vừa xóa. Nhãn menu, Pause và HUD căn giữa theo kích thước font, tự co khi dài; điểm cộng nổi được đặt dưới phần Level/Lines.
- `StartPreviewMode()` khởi tạo FX TEST với một khối L; `HardDrop()` trong chế độ này kích hoạt hiệu ứng nhưng không khóa khối hoặc tính điểm. Khối được ẩn ngay sau cú thả, rồi `AdvancePreviewBlock()` đưa khối tiếp theo trong chuỗi L/J/I/O/S/T/Z lên sau 0,45 giây. `main.cpp` tách vòng cập nhật FX TEST khỏi trọng lực và ghi High Score; giữ `Space` hoặc bật nút `AUTO DROP` để lặp sau khi khối mới hiện 0,28 giây. Các nút `DROP`, `AUTO DROP`, `FX COLOR`, `BACK TO MENU` đều bấm được bằng chuột.
- Hold (`C` hoặc `Shift`) lưu khối theo loại và tạo lại tại vị trí sinh; chỉ đổi một lần trước khi khối được khóa.
- Xoay thử các vị trí dịch ngang/lên khi vị trí ban đầu không hợp lệ; đây là wall kick đơn giản, chưa phải SRS chuẩn.
- Giữ trái/phải: di chuyển ngay, trễ ban đầu 0.17 giây, lặp mỗi 0.045 giây. Giữ xuống: lặp mỗi 0.045 giây và cộng điểm chỉ khi rơi thật.
