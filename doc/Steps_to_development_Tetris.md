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
        +ClearFullRows() int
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
        +MoveBlockDown() void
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
- Khởi tạo cửa sổ game với kích thước `500 × 620` px và tốc độ khung hình mục tiêu `SetTargetFPS(60)`.
- Nạp font chữ pixel `Font/monogram.ttf` qua `LoadFontEx("Font/monogram.ttf", 64, 0, 0)`.
- Khởi tạo đối tượng điều phối chính `Game game = Game();`.
- Định nghĩa hàm `EventTriggered(double interval)` sử dụng `GetTime()` và biến `lastUpdateTime` để kích hoạt rơi khối tự động theo chu kỳ `interval = 0.1` giây mà không làm đóng băng vòng lặp vẽ 60 FPS.

### Vòng lặp chính (`Game loop`)
Trong `while (WindowShouldClose() == false)` thực hiện tuần tự 3 pha mỗi frame:
1. **Cập nhật âm thanh & nhận phím:** `UpdateMusicStream(game.music)` và `game.HandleInput()`.
2. **Cập nhật trạng thái theo thời gian:** Nếu `EventTriggered(0.1)` trả về `true` → gọi `game.MoveBlockDown()`.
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
  - `KEY_DOWN` / `KEY_S` → `MoveBlockDown()` (`Move(1, 0)`) và cộng điểm Soft Drop `UpdateScore(0, 1)`
- **Mẫu di chuyển an toàn (Try-and-Rollback):** Mỗi hàm `MoveBlock*()` di chuyển thử 1 bước; nếu chạm biên hoặc đè ô đã có gạch (`IsBlockOutSide() || !BlockFits()`), lập tức dịch ngược lại để hủy bước đi không hợp lệ. Riêng `MoveBlockDown()` khi chạm đáy sẽ gọi `LockBlock()` để cố định khối xuống lưới.

---

## 5. Rotate the Blocks (`src/Block.cpp`, `src/Game.cpp`)

- **`Block::Rotate()`:** Tăng `rotationState` thêm `1`; nếu `rotationState == (int)cells.size()` thì quay vòng về `0` (nhờ dùng `cells.size()`, `OBlock` với 1 trạng thái sẽ luôn giữ nguyên `0`, các khối còn lại xoay vòng 4 hướng).
- **`Block::UndoRotation()`:** Giảm `rotationState` đi `1`; nếu âm (`-1`) thì quay về `cells.size() - 1`.
- **`Game::RotateBlock()`:** Nếu chưa `gameOver`, gọi `currentBlock.Rotate()`. Nếu vị trí sau xoay bị tràn lưới hoặc đè lên ô đã có khối (`IsBlockOutSide() || !BlockFits()`), gọi `UndoRotation()` để hoàn tác; nếu hợp lệ thì phát hiệu ứng `PlaySound(rotateSound)`.

---

## 6. Checking for Collisions (`src/Grid.cpp`, `src/Game.cpp`)

Kiểm tra va chạm được tách thành hai điều kiện độc lập:

1. **Va chạm biên lưới (`Grid::IsCellOutside` & `Game::IsBlockOutSide`):**
   - `Grid::IsCellOutside(row, col)` trả về `false` khi và chỉ khi `0 <= row < 20` và `0 <= col < 10`, ngược lại trả về `true`.
   - `Game::IsBlockOutSide()` duyệt cả 4 ô từ `currentBlock.GetCellPosition()`, chỉ cần 1 ô ra ngoài biên là coi như va chạm biên.
2. **Va chạm với các khối đã khóa (`Grid::IsCellEmpty` & `Game::BlockFits`):**
   - `Grid::IsCellEmpty(row, col)` kiểm tra `if (row < 0) return true;` trước để tránh truy cập ngoài mảng khi khối mới vừa sinh ở phía trên lưới (như `IBlock` khởi tạo với `rowOffset = -1`), sau đó trả về `grid[row][col] == 0`.
   - `Game::BlockFits()` trả về `false` nếu bất kỳ ô nào của `currentBlock` rơi vào ô đã có giá trị khác `0`.

## 7. Check for Completed Rows
## 8. Game over
## 9. Create User Interface
## 10. Add Score
## 11. Add next Blocks
## 12. Add sounds
