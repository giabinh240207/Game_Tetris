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

## 3. Tính năng phụ & Cải tiến (Extended) — Đối chiếu code hiện tại & Phương án kỹ thuật

Dưới đây là đánh giá chi tiết từng tính năng mở rộng khi đặt lên **nền tảng OOP hiện có** (`Game`, `Grid`, `Block`, `L..ZBlock`, `Position`, `colors`).

### 3.1. Âm thanh (`🟢 Đã hoàn thành ~80%`)

- **Đã có trong code (`src/Game.cpp`):**
  - Khởi tạo/đóng thiết bị âm thanh tự động theo vòng đời đối tượng (`InitAudioDevice()` trong `Game::Game()` và `CloseAudioDevice()` + `Unload*` trong `Game::~Game()`).
  - Phát nhạc nền liên tục (`Sounds/music.mp3` qua `UpdateMusicStream(game.music)` trong `main.cpp`).
  - Hiệu ứng âm thanh khi xoay khối (`Sounds/rotate.mp3`) và khi xóa hàng (`Sounds/clear.mp3`).
- **Phần cần hoàn thiện thêm:**
  - Thêm hiệu ứng âm thanh **Game Over** và **Hard Drop / Lock Block**.
  - Thêm phím tắt bật/tắt tiếng nhanh (`M` — `SetMasterVolume(0.0f / 1.0f)`) và thanh chỉnh âm lượng nhạc nền / SFX riêng (`SetMusicVolume`, `SetSoundVolume`).

### 3.2. Hoàn thiện & Cải tiến Gameplay cốt lõi (Ưu tiên triển khai ngay)

| Cải tiến | Mô tả | Cách tích hợp vào code hiện tại |
|---|---|---|
| **Sửa lỗi tính điểm 4 hàng & Reset** | Cộng điểm khi xóa 4 hàng (Tetris) và xóa điểm về `0` khi chơi lại | Thêm `case 4: score += 800;` (hoặc `1200`) vào `Game::UpdateScore()`; gán `score = 0;` trong `Game::Reset()`. |
| **Hard Drop (`Space`)** | Thả khối rơi ngay xuống vị trí thấp nhất hợp lệ | Trong `Game::HandleInput()` bắt `KEY_SPACE`: lặp `MoveBlockDown()` hoặc đẩy `rowOffset` tới khi chạm đáy, cộng `+2` điểm/ô rơi và gọi `LockBlock()`. |
| **Khối bóng (Ghost Piece)** | Hiển thị viền/màu mờ ở đáy nơi khối sẽ đáp xuống | Tạo bản sao `Block ghost = currentBlock;`, cho `ghost.Move(1, 0)` đến khi va chạm rồi lùi 1 dòng, vẽ bằng `DrawRectangleLines` hoặc màu có alpha thấp (`ColorAlpha`). |
| **Giữ khối (Hold Piece — `C`)** | Cất khối hiện tại sang ô riêng hoặc đổi với khối đang giữ | Thêm thuộc tính `Block holdBlock`, cờ `hasHold`, `canHold` trong `Game` (chỉ cho phép đổi 1 lần mỗi lượt rơi để tránh lạm dụng). |
| **Cấp độ (Level) & Tốc độ rơi động** | Càng xóa nhiều hàng, tốc độ rơi càng nhanh | Đưa biến `dropInterval` và `linesCleared` vào `Game` thay vì hardcode `EventTriggered(0.1)` trong `main.cpp`. |
| **Giữ phím liên tục (DAS / ARR)** | Giữ `←`/`→`/`↓` để khối trượt mượt thay vì phải nhấn nhả liên tục | Theo dõi thời gian nhấn giữ bằng `IsKeyDown()` kết hợp bộ đếm trễ ban đầu (DAS ~0.15s) và lặp (ARR ~0.04s). |
| **Wall Kick (SRS)** | Cho phép xoay khối khi sát tường hoặc sát khối khác bằng cách dịch nhẹ | Trong `Game::RotateBlock()`, nếu xoay tại chỗ bị va chạm thì thử lần lượt các độ lệch `(0,-1)`, `(0,1)`, `(-1,0)` trước khi `UndoRotation()`. |

### 3.3. Màn hình Menu & Tạm dừng / Tiếp tục (`Pause / Resume`)

- **Thực tế hiện tại:** `main.cpp` vào thẳng trạng thái chơi ngay khi khởi động, chưa có màn hình chờ và chưa có nút tạm dừng (`P` hoặc `Esc`).
- **Phương án kỹ thuật:**
  - Thêm `enum class GameState { MENU, PLAYING, PAUSED, GAME_OVER }` trong `Game` (hoặc một lớp quản lý màn hình).
  - Khi ở trạng thái `PAUSED`: tạm ngưng gọi `MoveBlockDown()`, gọi `PauseMusicStream(music)` (và `ResumeMusicStream(music)` khi tiếp tục), vẽ lớp phủ mờ `Fade(BLACK, 0.5f)` kèm chữ `"PAUSED"`.

### 3.4. Chế độ chơi & Độ khó (`Dễ / Trung bình / Khó`)

- **Thực tế hiện tại:** Chỉ có 1 chế độ chơi đơn và 1 tốc độ cố định `EventTriggered(0.1)` (khá nhanh — `10 ô/giây` ngay từ đầu).
- **Phương án kỹ thuật:**
  - Tạo `enum class Difficulty { EASY, MEDIUM, HARD }` gắn với tốc độ rơi ban đầu hợp lý hơn:
    - **Dễ:** `0.50s / ô` (tăng dần nhẹ theo level)
    - **Trung bình:** `0.28s / ô`
    - **Khó:** `0.12s / ô`
  - Cho phép chọn độ khó ngay trên màn hình `MENU` trước khi bắt đầu ván mới.

### 3.5. Bảng điểm cao (`High Score`) & Bảng xếp hạng

- **Thực tế hiện tại:** Điểm `score` chỉ lưu tạm trong RAM, tắt game là mất. Đây cũng là tính năng được **khuyến khích cộng điểm** trong tài liệu đồ án `SS004`.
- **Phương án kỹ thuật:**
  - Lưu điểm cao nhất hoặc Top 5–10 điểm cao kèm tên người chơi / thời gian vào file cục bộ (`data/highscore.txt` hoặc `data/leaderboard.json`) bằng `std::ifstream` / `std::ofstream`.
  - Tự động đọc file khi khởi tạo `Game`, cập nhật và ghi file ngay tại thời điểm `gameOver = true`, hiển thị thêm ô `BEST` bên dưới ô `Score`.

### 3.6. Chế độ chơi với máy (`AI` — 2 màn hình song song)

- **Đặc tả:** Hiển thị hai bàn chơi cạnh nhau (trái: người chơi, phải: máy tự chơi), AI có nhiều mức độ khó tương ứng với từng mô hình đánh giá.
- **Đánh giá mức độ sẵn sàng của code hiện tại:**
  - Vì logic game đã được đóng gói vào lớp `Game`, ý tưởng mở rộng thành **2 thực thể `Game playerGame; Game aiGame;`** trên một cửa sổ rộng hơn (ví dụ `1000 × 620`) là **rất khả thi**.
  - **Tuy nhiên**, hiện tại tọa độ vẽ lưới đang bị cố định cứng (`const int GRID_X = 11; const int GRID_Y = 11;` trong `Game.cpp` và `+11` trong `Grid::Draw()`). Cần tham số hóa `offsetX, offsetY` cho `Grid` và `Game` trước khi vẽ 2 màn hình cạnh nhau.
- **Thuật toán AI đề xuất (Heuristic Search):**
  - Với mỗi khối `currentBlock`, AI duyệt toàn bộ `(rotationState, col)` hợp lệ, mô phỏng thả xuống đáy trên bản sao `Grid` và chấm điểm bàn cờ bằng hàm đánh giá:
    $$\text{Score} = w_1 \cdot \text{CompleteLines} - w_2 \cdot \text{AggregateHeight} - w_3 \cdot \text{Holes} - w_4 \cdot \text{Bumpiness}$$
  - **Phân chia độ khó AI:**
    - *AI Dễ:* Chỉ xét khối hiện tại, thêm nhiễu ngẫu nhiên hoặc tốc độ thao tác chậm.
    - *AI Trung bình:* Tối ưu trọng số Heuristic cơ bản (1-ply lookahead).
    - *AI Khó:* Xét tổ hợp 2 bước (`currentBlock` + `nextBlock`, 2-ply lookahead) và thao tác nhanh.

### 3.7. Đổi hình dạng khối theo mức điểm (kiểu Block Blast), Đổi giao diện & Hiệu ứng Particle

- **Đổi hình dạng khối theo mức điểm:**
  - Nhờ thiết kế kế thừa từ `Block` (`src/Block.h`, `src/Blocks.cpp`), có thể tạo thêm các lớp khối mở rộng (khối 5 ô Pentomino, khối dấu `+`, khối chữ `U`, khối `3×3`...) và mở khóa dần trong `Game::GetAllBlocks()` khi `score` vượt ngưỡng (ví dụ `> 1000`, `> 3000`).
- **Đổi giao diện (Theme) theo màn / điểm:**
  - Tách bảng màu trong `src/colors.cpp` thành `Theme` (Neon, Pastel, Retro Classic) thay vì `const Color` toàn cục để chuyển theme tức thì khi lên cấp.
- **Hiệu ứng Particle (khuyến khích trong đồ án SS004):**
  - Tạo struct/class `Particle` nhỏ sinh các hạt vỡ màu sắc tại vị trí hàng vừa bị xóa trong `Grid::ClearFullRows()` và rung nhẹ màn hình (screen shake) khi xóa 4 hàng (Tetris).

### 3.8. Chế độ nhiều người chơi (`Multiplayer`)

- **Phương án cục bộ (Local 2P trên cùng máy — khả thi nhất):**
  - Người chơi 1 dùng `A / D / S / W` (+ `Left Shift` Hard Drop), Người chơi 2 dùng `← / → / ↓ / ↑` (+ `Enter` hoặc `Right Shift`).
  - Chia sẻ chung kiến trúc 2 thực thể `Game` cạnh nhau giống chế độ AI; khi một bên xóa từ 2 hàng trở lên sẽ đẩy thêm **hàng rác (garbage lines)** có 1 ô trống sang bảng của đối thủ.
- **Phương án qua mạng (LAN/Online):** Đánh giá độ khó **cao** (cần đồng bộ trạng thái socket, xử lý độ trễ), xếp vào giai đoạn cuối cùng nếu còn thời gian.

---

## 4. Đánh giá kiến trúc OOP hiện tại & Các điểm cần chuẩn hóa trước khi mở rộng

Kiến trúc hiện tại (`Position` → `Block`/`L..ZBlock` + `Grid` → `Game` → `main`) đã tách bạch vai trò các lớp rất tốt, tuy nhiên cần xử lý một số **nợ kỹ thuật (technical debt)** nhỏ sau đây trước khi code các tính năng mở rộng:

| STT | Vị trí trong code | Vấn đề hiện tại | Hướng chuẩn hóa đề xuất |
|:---:|---|---|---|
| 1 | `src/Game.cpp` (`Reset`) | Gọi `UpdateScore(0, 0)` nên không reset điểm về `0` | Đặt `score = 0; gameOver = false;` tường minh trong `Reset()`. |
| 2 | `src/Game.cpp` (`UpdateScore`) | Thiếu `case 4:` (xóa 4 hàng không được cộng điểm) | Bổ sung `case 4: score += 800;` (hoặc `1200`). |
| 3 | `src/Game.h` | Đang `#include "Blocks.cpp"` trực tiếp trong file header | Tách khai báo ra `Blocks.h` và phần cài đặt sang `Blocks.cpp` theo chuẩn C++. |
| 4 | `src/Game.cpp` & `src/Grid.cpp` | Tọa độ vẽ lưới bị hardcode `11, 11` ở nhiều nơi | Truyền `offsetX, offsetY` vào constructor `Grid` và `Game` để tái sử dụng cho chế độ 2 màn hình (AI / 2P). |
| 5 | `src/main.cpp` | Tốc độ rơi `EventTriggered(0.1)` và UI `Score`/`Next` nằm trong `main()` | Đưa logic bộ đếm thời gian rơi và vẽ UI hoàn toàn vào lớp `Game` (hoặc lớp `UIRenderer`). |
| 6 | `src/Grid.h` | Khai báo mảng `int grid[20][20]` trong khi chỉ dùng `20 × 10` | Thu gọn về `grid[20][10]` (hoặc `std::array<std::array<int, 10>, 20>`) cho khớp kích thước thực tế. |
| 7 | `src/colors.h` / `colors.cpp` | `colors.h` khai báo `darkGray`, `colors.cpp` định nghĩa `darkGrey` | Thống nhất lại tên biến `darkGrey` (hoặc `darkGray`) giữa `.h` và `.cpp`. |
| 8 | `src/Tetris.exe` | Còn sót file biên dịch Windows cũ trong thư mục `src/` | Xóa file nhị phân khỏi git và giữ quy tắc `.gitignore` sạch sẽ. |

---

## 5. Thứ tự ưu tiên phát triển (cập nhật theo tiến độ thực tế)

| Giai đoạn | Nội dung | Trạng thái |
|:---:|---|---|
| **0** | **Vá lỗi & hoàn thiện Core:** sửa `Reset()`, thêm `case 4`, thêm Hard Drop (`Space`), tách `Blocks.h`, chuẩn hóa `offsetX/Y` | 🔜 Ưu tiên làm ngay |
| **1** | **Trải nghiệm cơ bản hoàn chỉnh:** Menu chính, Tạm dừng/Tiếp tục (`P`), 3 mức độ khó, tăng tốc theo Level, Ghost Piece, Hold (`C`), âm thanh Game Over & tắt tiếng | ⬜ Kế tiếp |
| **2** | **Lưu trữ điểm số:** Lưu High Score & Bảng xếp hạng ra file cục bộ | ⬜ Sau Giai đoạn 1 |
| **3** | **Chế độ chơi với máy (AI):** Tách 2 màn hình song song, thuật toán Heuristic theo nhiều mức độ khó | ⬜ Trung hạn |
| **4** | **Sáng tạo & Đồ họa:** Đổi hình dạng khối theo điểm (Block Blast), đổi Theme giao diện, hiệu ứng Particle | ⬜ Nâng cao |
| **5** | **Multiplayer:** Chế độ 2 người chơi cục bộ (chia bàn phím) hoặc qua mạng | ⬜ Sau cùng |

---

## 6. Ghi chú

- Tài liệu này bám sát trạng thái mã nguồn hiện tại trên nhánh `main` và lộ trình đồ án môn **SS004**.
- Mỗi tính năng mới nên phát triển trên nhánh Git riêng (`feature/<ten-tinh-nang>`) trước khi merge vào `main` để đảm bảo quy trình làm việc nhóm.

