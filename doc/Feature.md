# Tài liệu kỹ thuật & Phân tích tính năng: Game Tetris (OOP C++ / Raylib)

> Tài liệu này đối chiếu trực tiếp giữa **đặc tả yêu cầu ban đầu** (file `Tính năng của game tetris.pdf` và `Đồ án môn SS004.pdf`) với **mã nguồn OOP hiện tại trong `src/`**, nhằm theo dõi tiến độ, phát hiện các điểm cần vá và định hướng triển khai các tính năng cải tiến.

---

## 1. Tổng quan & Bảng tổng hợp tiến độ

Các tính năng của game Tetris được chia thành hai nhóm:

- **Tính năng chính (Core):** Bắt buộc phải có để game chơi được hoàn chỉnh ở chế độ cơ bản.
- **Tính năng phụ & Cải tiến (Extended):** Phát triển thêm để nâng cao trải nghiệm, đáp ứng tiêu chí sáng tạo của đồ án môn **SS004** (âm thanh, chế độ chơi, AI, bảng xếp hạng, hiệu ứng, multiplayer...).

### Bảng đối chiếu nhanh trạng thái hiện tại

| Nhóm | Tính năng | Trạng thái | Đối chiếu mã nguồn (`src/`) |
|---|---|---|---|
| **Core** | Giao diện game (`Board`, `Score`, `Next`, `GAME OVER`) | ✅ Đã hoàn thành | `src/main.cpp`, `Grid::Draw()`, `Game::Draw()` |
| **Core** | 7 loại khối Tetromino + sinh khối ngẫu nhiên 7-bag | ✅ Đã hoàn thành | `Block`, `L..ZBlock` (`src/Blocks.cpp`), `Game::GetRandomBlock()` |
| **Core** | Xoay khối (`↑` / `W`) kèm kiểm tra va chạm | ✅ Đã hoàn thành | `Block::Rotate()`, `UndoRotation()`, `Game::RotateBlock()` |
| **Core** | Hiển thị khối tiếp theo (`Next piece`) | ✅ Đã hoàn thành | `nextBlock` trong `Game::Draw()` |
| **Core** | Xóa hàng đầy & dồn hàng phía trên xuống | ✅ Đã hoàn thành | `Grid::ClearFullRows()`, `IsRowFull()`, `ClearRow()`, `MoveRowDown()` |
| **Core** | Điều khiển di chuyển trái / phải / rơi nhanh | ⚠️ Hoàn thành phần lớn | Có `←/A`, `→/D`, `↓/S`, `↑/W`; **chưa có `Space` (Hard Drop)** |
| **Core** | Tính điểm khi xóa hàng & rơi nhanh | ⚠️ Hoàn thành phần lớn | Có 1/2/3 hàng (`100/300/500`) & Soft Drop (`+1`); **thiếu `case 4` (Tetris 4 hàng)** |
| **Core** | Phát hiện Game Over & chơi lại (`Enter`) | ⚠️ Hoàn thành phần lớn | Có `gameOver`, `Enter` → `Reset()`; **`Reset()` chưa đặt lại `score = 0`** |
| **Extended** | Âm thanh (nhạc nền + hiệu ứng xoay/xóa hàng) | 🟢 Đã làm ~80% | `Sounds/music.mp3`, `rotate.mp3`, `clear.mp3` trong `Game` |
| **Extended** | Màn hình Menu, Tạm dừng/Tiếp tục (`Pause/Resume`) | ⬜ Chưa triển khai | Vào thẳng màn hình chơi trong `main.cpp` |
| **Extended** | Độ khó (Dễ / Trung bình / Khó) & tăng tốc theo Level | ⬜ Chưa triển khai | Đang cố định `EventTriggered(0.1)` trong `main.cpp` |
| **Extended** | High Score & Bảng xếp hạng (lưu file) | ⬜ Chưa triển khai | Mới lưu `score` trong RAM |
| **Extended** | Chơi với máy (AI — 2 màn hình song song) | ⬜ Chưa triển khai | Cần chuẩn hóa tọa độ vẽ lưới trước khi nhân bản `Game` |
| **Extended** | Đổi hình dạng khối (Block Blast), đổi giao diện, Particle | ⬜ Chưa triển khai | Có thể mở rộng trực tiếp qua kế thừa `Block` và `colors.cpp` |
| **Extended** | Chế độ nhiều người chơi (Multiplayer) | ⬜ Chưa triển khai | Giai đoạn cuối sau khi ổn định Core & AI |

---

## 2. Tính năng chính (Core) — Đối chiếu chi tiết với code

### 2.1. Giao diện game (`✅ Đã hoàn thành`)

- **Đặc tả:** Vẽ khu vực bảng chơi, khung khối tiếp theo, bảng điểm.
- **Hiện trạng trong code:**
  - Cửa sổ kích thước `500 × 620` px, `60 FPS`, tiêu đề `"raylib Tetris"`, dùng font pixel `Font/monogram.ttf` (`LoadFontEx(..., 64, 0, 0)`), nền `darkBlue` (`{44, 44, 127, 255}`).
  - **Bảng chơi (Board):** Lưới `20 hàng × 10 cột`, mỗi ô `30 × 30` px (vẽ `29 × 29` để tạo viền lưới `1` px), đặt tại tọa độ `(11, 11)`. Dùng `BeginScissorMode(11, 11, 10 * cellSize, 20 * cellSize)` trong `Game::Draw()` để cắt phần khối tràn lên phía trên lưới.
  - **Bảng điểm (`Score`):** Khung bo góc `lightBlue` tại `{320, 55, 170, 60}`, chữ `"Score"` ở `{355, 15}` và giá trị điểm căn giữa tự động bằng `MeasureTextEx()`.
  - **Khung khối tiếp theo (`Next`):** Khung bo góc `lightBlue` tại `{320, 215, 170, 180}`, chữ `"Next"` ở `{370, 175}`.
  - **Thông báo Game Over:** Hiện chữ `"GAME OVER"` tại `{320, 450}` khi `game.gameOver == true`.

### 2.2. Bảy loại khối (Tetromino) & Cơ chế sinh khối (`✅ Đã hoàn thành`)

- **Đặc tả:** Game có 7 khối khác nhau rơi từ trên xuống.
- **Hiện trạng trong code:**
  - Lớp cơ sở `Block` (`src/Block.h`, `src/Block.cpp`) kết hợp 7 lớp con kế thừa trong `src/Blocks.cpp` và bảng màu trong `src/colors.cpp` (`GetCellColors()`, chỉ số `0` là `darkGrey` cho ô trống):

| `id` | Lớp C++ | Màu thực tế (`colors.cpp`) | Số trạng thái xoay | Vị trí xuất phát (`Move`) |
|:---:|---|---|:---:|---|
| `1` | `LBlock` | Cam (`orange`: `230, 120, 20`) | 4 | `Move(0, 3)` |
| `2` | `JBlock` | Xanh dương (`blue`: `30, 80, 230`) | 4 | `Move(0, 3)` |
| `3` | `IBlock` | Xanh lơ (`cyan`: `30, 190, 220`) | 4 | `Move(-1, 3)` |
| `4` | `OBlock` | Vàng (`yellow`: `240, 220, 30`) | 1 | `Move(0, 4)` |
| `5` | `SBlock` | Xanh lá (`green`: `50, 200, 50`) | 4 | `Move(0, 3)` |
| `6` | `TBlock` | Tím (`magenta`: `200, 50, 200`) | 4 | `Move(0, 3)` |
| `7` | `ZBlock` | Đỏ (`red`: `240, 70, 20`) | 4 | `Move(0, 3)` |

  - **Thuật toán sinh khối 7-Bag (`Game::GetRandomBlock()`):** Sử dụng `std::mt19937` với `random_device` để rút ngẫu nhiên không lặp lại từ túi 7 khối (`blocks`), khi túi rỗng mới nạp lại bằng `GetAllBlocks()`. Nhờ vậy người chơi không bị lặp liên tiếp 1 loại khối quá nhiều lần.

### 2.3. Xoay khối (`✅ Đã hoàn thành`)

- **Đặc tả:** Người chơi xoay khối đang rơi để xếp vào vị trí phù hợp.
- **Hiện trạng trong code:**
  - `Block::Rotate()` tăng `rotationState` theo vòng tròn `0 -> 1 -> 2 -> 3 -> 0` (riêng `OBlock` chỉ có 1 trạng thái).
  - `Game::RotateBlock()` thử xoay khối; nếu `IsBlockOutSide() || BlockFits() == false` thì hoàn tác bằng `currentBlock.UndoRotation()`, ngược lại phát âm thanh `rotateSound`.
  - *Ghi chú cải tiến:* Chưa hỗ trợ **Wall Kick (SRS)** — khi khối sát mép trái/phải hoặc sát khối khác sẽ không tự dịch nhẹ sang cạnh để xoay mà bị giữ nguyên trạng thái.

### 2.4. Khối tiếp theo — Next piece (`✅ Đã hoàn thành`)

- **Đặc tả:** Hiển thị khối tiếp theo để người chơi lên kế hoạch.
- **Hiện trạng trong code:**
  - Thuộc tính `nextBlock` được khởi tạo ngay trong `Game::Game()` và cập nhật mỗi lần `LockBlock()`.
  - Trong `Game::Draw()`, khối tiếp theo được căn chỉnh tọa độ riêng để nằm gọn giữa khung `Next`:
    - `IBlock` (`id == 3`): `nextBlock.Draw(255, 290)`
    - `OBlock` (`id == 4`): `nextBlock.Draw(255, 280)`
    - Các khối còn lại: `nextBlock.Draw(270, 270)`

### 2.5. Xóa hàng (`✅ Đã hoàn thành`)

- **Đặc tả:** Khi hàng ngang được lấp đầy thì xóa, dồn các hàng trên xuống và cộng điểm.
- **Hiện trạng trong code:**
  - `Grid::ClearFullRows()` duyệt từ hàng đáy (`row = 19`) lên đỉnh (`row = 0`) trong một lần quét:
    - Nếu `IsRowFull(row)` đúng → gọi `ClearRow(row)` và tăng biến đếm `completed`.
    - Nếu hàng chưa đầy và `completed > 0` → gọi `MoveRowDown(row, completed)` để kéo hàng xuống đúng `completed` bậc.
  - Khi `LineClear > 0` trong `Game::LockBlock()`, game gọi `UpdateScore(LineClear, 0)` và phát `clearSound`.

### 2.6. Tính điểm (`⚠️ Cần bổ sung case 4`)

- **Đặc tả:** Điểm số được cộng khi xóa hàng và hiển thị liên tục trên giao diện.
- **Hiện trạng trong `Game::UpdateScore(int LineClear, int moveBlockDown)`:**
  - Xóa **1 hàng**: `+100` điểm
  - Xóa **2 hàng**: `+300` điểm
  - Xóa **3 hàng**: `+500` điểm
  - Nhấn xuống nhanh (**Soft Drop**): `+1` điểm mỗi bước (`UpdateScore(0, 1)`)
- **⚠️ Lỗi/Thiếu sót phát hiện trong code:**
  - Lệnh `switch (LineClear)` hiện **chỉ có `case 1`, `case 2`, `case 3`** — chưa có `case 4:` (khi người chơi dùng khối `I` xóa 4 hàng cùng lúc — **Tetris**, hàm rơi vào `default` và cộng `0` điểm). Cần bổ sung `case 4: score += 800;` (hoặc `1200`).

### 2.7. Điều khiển (`⚠️ Thiếu Hard Drop Space`)

- **Đối chiếu giữa đặc tả và `Game::HandleInput()`:**

| Phím theo đặc tả | Phím hiện tại trong code | Chức năng | Trạng thái |
|---|---|---|---|
| `→` | `→` hoặc `D` | Di chuyển khối sang phải (`MoveBlockRight()`) | ✅ Đã có |
| `←` | `←` hoặc `A` | Di chuyển khối sang trái (`MoveBlockLeft()`) | ✅ Đã có |
| `↓` | `↓` hoặc `S` | Rơi nhanh xuống 1 ô + cộng 1 điểm (Soft Drop) | ✅ Đã có |
| `↑` | `↑` hoặc `W` | Xoay khối (`RotateBlock()`) | ✅ Đã có |
| `Space` | *Chưa cài đặt* | Thả khối rơi thẳng xuống đáy ngay lập tức (Hard Drop) | ⬜ Cần bổ sung |
| *(Bổ sung)* | `Enter` | Chơi lại khi `gameOver == true` (`Reset()`) | ✅ Đã có |

- *Lưu ý thêm:* Hiện `HandleInput()` dùng `IsKeyPressed()` (chỉ nhận mỗi lần bấm rời rạc, giữ phím liên tục chưa tự trượt/rơi nhanh).

### 2.8. Game Over & Chơi lại (`⚠️ Cần sửa Reset điểm`)

- **Đặc tả:** Game kết thúc khi có khối chạm đỉnh bảng chơi.
- **Hiện trạng trong code:**
  - Trong `Game::LockBlock()`, sau khi gán `currentBlock = nextBlock`, nếu `BlockFits() == false` thì đặt `gameOver = true`, đồng thời dịch khối mới lên trên (`while (!BlockFits()) currentBlock.Move(-1, 0);`) để không vẽ đè lên khối cũ (phần nhô lên trên lưới bị cắt bởi `BeginScissorMode`).
  - Khi `gameOver == true`, nhấn `Enter` sẽ gọi `Game::Reset()`.
- **⚠️ Lỗi phát hiện trong `Game::Reset()` (`src/Game.cpp` dòng 158–165):**
  - Hiện `Reset()` đang gọi `UpdateScore(0, 0)` thay vì `score = 0;`. Vì `UpdateScore` cộng dồn `score += moveBlockDown`, nên **điểm của ván cũ không bị xóa về `0` khi bấm `Enter` chơi lại**.

---

## 3. Tính năng phụ (Extended)

### 3.1. Âm thanh

Có âm thanh trong lúc chơi (nhạc nền, hiệu ứng xoay khối, xóa hàng, game over).

### 3.2. Chế độ chơi (Game mode)

| Chế độ | Mô tả |
|---|---|
| Chơi một mình | Người chơi tự chơi, đua điểm cao |
| Chơi với máy | Đấu với AI (xem mục 3.5) |
| Chơi với bạn bè | Chế độ nhiều người chơi (xem mục 3.6) |

### 3.3. Độ khó

Ba mức độ khó: **Dễ**, **Trung bình**, **Khó**. Mỗi mức độ có tốc độ rơi của khối khác nhau (độ khó càng cao, khối rơi càng nhanh).

### 3.4. Tạm dừng và tiếp tục

Cho phép dừng game giữa chừng và tiếp tục chơi lại từ trạng thái đang dừng.

### 3.5. Bảng điểm và bảng xếp hạng

- Lưu điểm cao nhất (high score).
- Xây dựng bảng xếp hạng.

### 3.6. Chơi với máy (AI)

- Xây dựng thuật toán AI để máy tự chơi Tetris.
- Hiển thị **hai màn hình Tetris riêng biệt** cạnh nhau: một bên người chơi, một bên máy chơi (giống một trận đấu giải).
- AI có nhiều mức độ khó, tương ứng với từng mô hình.

### 3.7. Chế độ nhiều người chơi (Multiplayer)

- Chơi cùng bạn bè.
- Đánh giá độ khó phát triển: **cao**, nên làm sau cùng.

### 3.8. Đổi hình dạng khối theo mức điểm

- Khi đạt một mức điểm cụ thể, hình dạng các khối sẽ thay đổi (tham khảo cơ chế của game Block Blast).
- Mục đích ghi trong bản gốc: "để đi kiếm access".

### 3.9. Đổi giao diện chơi (cân nhắc)

Có thể thêm việc đổi luôn giao diện chơi theo mức điểm hoặc theo màn. Tính năng này cần xem xét thêm.

---

## 4. Thứ tự ưu tiên phát triển (đề xuất)

| Giai đoạn | Nội dung |
|---|---|
| 1 | Toàn bộ tính năng chính (mục 2) |
| 2 | Âm thanh, tạm dừng/tiếp tục, độ khó |
| 3 | Bảng điểm, high score, bảng xếp hạng |
| 4 | Chế độ chơi với máy (AI) |
| 5 | Đổi hình dạng khối, đổi giao diện |
| 6 | Multiplayer |

---

## 5. Ghi chú

- Các mục ở phần tính năng phụ có thể điều chỉnh thứ tự tùy thời gian và nguồn lực.
- Mục 3.8 và 3.9 cần được thống nhất rõ phạm vi trước khi triển khai.
