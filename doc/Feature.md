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
| **Core** | Xoay khối (`↑` mặc định) theo SRS | ✅ Đã hoàn thành | `Block::Rotate()`, `UndoRotation()`, `Game::RotateBlock()` |
| **Core** | Hiển thị khối tiếp theo (`Next piece`) | ✅ Đã hoàn thành | `nextBlock` trong `Game::Draw()` |
| **Core** | Xóa hàng đầy & dồn hàng phía trên xuống | ✅ Đã hoàn thành | `Grid::ClearFullRows()`, `IsRowFull()`, `ClearRow()`, `MoveRowDown()` |
| **Core** | Di chuyển, xoay, Soft Drop và Hard Drop | ✅ Đã có | `←`, `→`, `↓`, `↑`, `Space` mặc định; đổi được trong Settings trong `Game::HandleInput()` và `Game::HardDrop()` |
| **Core** | Tính điểm khi xóa hàng & rơi nhanh | ✅ Đã có | Xóa 1/2/3/4 hàng (`100/300/500/800`), Soft Drop (`+1`/hàng rơi thật) và Hard Drop (`+2`/hàng) |
| **Core** | Phát hiện Game Over & chơi lại (`Enter`) | ✅ Đã hoàn thành | Có `gameOver`, `Enter` → `Reset()` (reset lưới, khối và `score = 0`) |
| **Trải nghiệm** | Sảnh chờ và hướng dẫn phím | ✅ Đã có | `DrawStartMenu()` trong `src/main.cpp`; `Enter` bắt đầu ván |
| **Trải nghiệm** | Hướng dẫn tương tác tự chạy | ✅ Trên nhánh `codex/ccw-advanced-scoring` | `DrawTutorialScreen()` trong `src/main.cpp`, `Game::PrepareTutorial()`; bốn bài lặp, đổi bài bằng chuột, `Esc` về menu chính, điểm thưởng hiện trong bảng chơi, không lưu điểm |
| **Trải nghiệm** | Hiệu ứng khi xóa hàng | ✅ Đã có | Chớp sáng tại hàng xóa và hiện điểm cộng trong `Game::Draw()` |
| **Extended** | Âm thanh (nhạc nền + hiệu ứng xoay/xóa hàng) | 🟢 Đã làm ~80% | `Sounds/*.ogg`, `menu_click.wav`, `rotate.mp3`, `clear.mp3` trong `Game` |
| **Extended** | Tạm dừng/Tiếp tục (`Esc`, `P` hoặc `F1`) | ✅ Đã có | `main.cpp` mở menu Pause bằng icon; `Game` dừng điều khiển và nhạc, nhịp rơi được đặt lại |
| **Gameplay** | Ghost Piece, Hold, wall kick và giữ phím | ✅ Đã có trên nhánh `codex/ghost-hold-wall-kick-repeat` | `Game::Draw()`, `HoldBlock()`, `RotateBlock()`, `HandleInput()` |
| **Extended** | Chọn độ khó trong Menu | ✅ Đã vào `main` qua PR #12 | Bấm chuột vào Easy/Normal/Hard rồi `START`; phím mũi tên/số và `Enter` vẫn dùng được |
| **Extended** | Level tăng tốc | ✅ Đã vào `main` qua PR #12 | Mỗi 10 hàng xóa tăng Level; nhịp rơi nhân `0.85`, sàn `0.08s` |
| **Extended** | High Score & Bảng xếp hạng | ✅ Đã vào `main` qua PR #12 | Trong ván hiện vương miện + điểm cao; Top 10 xem từ nút `HIGHSCORES` ở menu |
| **Extended** | Bật/tắt tiếng | ✅ Có trên nhánh `codex/player-settings-srs-audio` | Settings ở sảnh chờ lưu riêng Music/SFX/Shake; menu Pause có icon Sound/Shake |
| **Extended** | Chơi với máy (AI — 2 màn hình song song) | ✅ Trên nhánh `feat/AI-for-Game` | `TetrisAI` (Heuristic Search), `AIPlayer`, `VersusMatch`, `RotationSystem`; giao diện trong `UIManager::DrawVersusMatch()` |
| **Extended** | Đổi hình dạng/màu khối theo điểm, Theme, Particle | ⬜ Chưa triển khai | Đã có chớp sáng khi xóa hàng; chưa có đổi màu theo mốc điểm hoặc hệ Particle |
| **Extended** | Chế độ nhiều người chơi (Local 2P) | ✅ Trên nhánh `feat/AI-for-Game` | `TwoPlayerMatch`, `ControlScheme`; chơi qua mạng chưa làm |

---

## 2. Tính năng chính (Core) — Đối chiếu chi tiết với code

### 2.1. Giao diện game (`✅ Đã hoàn thành`)

- **Đặc tả:** Vẽ khu vực bảng chơi, khung khối tiếp theo, bảng điểm.
- **Hiện trạng trong code:**
  - Cửa sổ kích thước `700 × 620` px, `60 FPS`, tiêu đề `"Tetris - Player Settings"`, dùng font pixel `Font/monogram.ttf` (`LoadFontEx(..., 64, 0, 0)`), nền `darkBlue` (`{44, 44, 127, 255}`).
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
  - Khi xoay vướng tường hoặc khối đã khóa, `RotateBlock()` thử các vị trí lệch ngang và lên trên trước khi hoàn tác. Trên nhánh `codex/player-settings-srs-audio`, dùng bảng SRS theo trạng thái: 5 vị trí thử riêng cho I và J/L/S/T/Z, O giữ nguyên.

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
  - Khi khối khóa, `Game::LockBlock()` gọi `AwardLockScore()` để tính xóa hàng, T-Spin, Combo và Back-to-Back; xóa hàng phát `clearSound`.
  - `Grid::ClearFullRows()` cũng có thể trả về danh sách chỉ số hàng vừa xóa. `Game::Draw()` dùng danh sách đó để chớp sáng trong `0.45s` và hiện điểm thưởng cùng nhãn T-Spin/Combo/B2B trong `0.85s`.

### 2.6. Tính điểm (`✅ Đã có 4 hàng và Soft Drop hợp lệ`)

- **Đặc tả:** Điểm số được cộng khi xóa hàng và hiển thị liên tục trên giao diện.
- **Hiện trạng trong `Game::UpdateScore(int LineClear, int moveBlockDown)`:**
  - Xóa **1 hàng**: `+100` điểm
  - Xóa **2 hàng**: `+300` điểm
  - Xóa **3 hàng**: `+500` điểm
  - Xóa **4 hàng**: `+800` điểm
  - Nhấn xuống nhanh (**Soft Drop**): `+1` điểm mỗi hàng khối thực sự rơi (`UpdateScore(0, 1)`)
  - Nhấn `Space` (**Hard Drop**): `+2` điểm mỗi hàng rơi (`Game::HardDrop()`)
- `MoveBlockDown()` trả về `true` khi di chuyển thành công; nếu gặp đáy/khối khác, hàm trả `false` và bắt đầu lock delay 0,5 giây; `HardDrop()` vẫn khóa ngay. `HandleInput()` chỉ cộng điểm Soft Drop khi nhận `true`.
- T-Spin yêu cầu khối T vừa xoay thành công là hành động di chuyển cuối cùng và ít nhất 3/4 góc quanh tâm T bị chắn. Xoay không xóa hàng `+400`; xóa 1/2/3 hàng lần lượt `+800/+1200/+1600`.
- Back-to-Back thưởng thêm 50% điểm gốc cho Tetris/T-Spin xóa hàng tiếp theo trong chuỗi; lượt không xóa hàng không ngắt chuỗi, xóa hàng thường ngắt. Combo thưởng `50 × (số lượt xóa hàng liên tiếp − 1)`, đặt khối không xóa hàng sẽ reset Combo.
- Settings lưu phiên bản 2 với 8 phím, thêm xoay trái mặc định `Z`; file phiên bản 1 được nạp và tự bổ sung phím mới.

### 2.7. Điều khiển (`✅ Đã có Hard Drop, Pause, Hold và giữ phím`)

- **Đối chiếu giữa đặc tả và `Game::HandleInput()`:**

| Phím theo đặc tả | Phím hiện tại trong code | Chức năng | Trạng thái |
|---|---|---|---|
| `→` | `→` mặc định | Di chuyển khối sang phải (`MoveBlockRight()`) | ✅ Đã có |
| `←` | `←` mặc định | Di chuyển khối sang trái (`MoveBlockLeft()`) | ✅ Đã có |
| `↓` | `↓` mặc định | Rơi xuống 1 ô, cộng 1 điểm nếu thật sự di chuyển (Soft Drop) | ✅ Đã có |
| `↑` | `↑` mặc định | Xoay khối (`RotateBlock()`) | ✅ Đã có |
| `Z` | `Z` mặc định, đổi được trong Settings | Xoay ngược chiều theo SRS | ✅ Đã có |
| `C` mặc định | `C` mặc định | Cất/đổi khối trong Hold, một lần mỗi khối | ✅ Đã có |
| `Space` | `Space` | Thả khối xuống vị trí thấp nhất, khóa ngay và cộng `+2` điểm/hàng rơi | ✅ Đã có |
| *(Bổ sung)* | `Esc`, `P` hoặc `F1` | Mở/đóng menu Pause, tạm dừng / tiếp tục cả nhạc nền | ✅ Đã có |
| *(Bổ sung)* | `Enter` | Chơi lại khi `gameOver == true` (`Reset()`) | ✅ Đã có |
| *(Bổ sung)* | `Esc` tại sảnh chờ | Thoát game; trên bảng điểm trở về sảnh chờ | ✅ Đã có |

- Giữ trái/phải sẽ di chuyển ngay, chờ `0.17s` rồi lặp mỗi `0.045s`; giữ xuống lặp mỗi `0.045s`. Tạm dừng hoặc đổi Hold đặt lại nhịp phím. Ghost Piece hiện viền trắng mờ ở vị trí đáp, không xuất hiện khi Game Over.

### 2.8. Game Over & Chơi lại (`✅ Đã hoàn thành`)

- **Đặc tả:** Game kết thúc khi có khối chạm đỉnh bảng chơi.
- **Hiện trạng trong code:**
  - Trong `Game::LockBlock()`, sau khi gán `currentBlock = nextBlock`, nếu `BlockFits() == false` thì đặt `gameOver = true`, đồng thời dịch khối mới lên trên (`while (!BlockFits()) currentBlock.Move(-1, 0);`) để không vẽ đè lên khối cũ (phần nhô lên trên lưới bị cắt bởi `BeginScissorMode`).
  - Khi `gameOver == true`, nhấn `Enter` sẽ đặt `gameOver = false` và gọi `Game::Reset()` để khởi tạo lại lưới (`grid.Initialize()`), nạp lại túi khối, sinh `currentBlock`/`nextBlock` mới và đặt lại `score = 0`.

---

## 3. Tính năng phụ & Cải tiến (Extended) — Đối chiếu code hiện tại & Phương án kỹ thuật

Dưới đây là đánh giá chi tiết từng tính năng mở rộng khi đặt lên **nền tảng OOP hiện có** (`Game`, `Grid`, `Block`, `L..ZBlock`, `Position`, `colors`).

### 3.1. Âm thanh (`🟢 Đã hoàn thành ~80%`)

- **Đã có trong code (`src/Game.cpp`):**
  - Khởi tạo/đóng thiết bị âm thanh tự động theo vòng đời đối tượng (`InitAudioDevice()` trong `Game::Game()` và `CloseAudioDevice()` + `Unload*` trong `Game::~Game()`).
  - Phát nhạc CC0 đã chọn (`Sounds/*.ogg` qua `UpdateMusicStream(game.music)` trong `main.cpp`).
  - Hiệu ứng âm thanh khi xoay khối (`Sounds/rotate.mp3`) và khi xóa hàng (`Sounds/clear.mp3`).
- **Phần cần hoàn thiện thêm:**
  - Hiện đã có âm thanh Hard Drop và Lock Block; Game Over dùng tiếng pop khi mở menu kết thúc, có thể bổ sung âm riêng sau.
  - Settings bật/tắt riêng MUSIC/SFX/SHAKE, chọn hai track CC0 và lưu cấu hình; menu Pause có nút Sound/Shake.

### 3.2. Hoàn thiện & Cải tiến Gameplay cốt lõi (Ưu tiên triển khai ngay)

| Cải tiến | Mô tả | Cách tích hợp vào code hiện tại |
|---|---|---|
| **Khối bóng (Ghost Piece)** | ✅ Đã có | Sao chép khối, dò vị trí đáp và vẽ viền trắng mờ bên dưới khối hiện tại. |
| **Giữ khối (Hold Piece — `C`/`Shift`)** | ✅ Đã có | Lưu khối trong ô Hold; đổi một lần cho tới khi khối được khóa. UI hiện `EMPTY`, `READY` hoặc `USED - DROP FIRST` để người chơi biết khi nào đổi tiếp được. |
| **Cấp độ (Level) & Tốc độ rơi động** | ✅ Đã có | `Game` đếm hàng xóa và tính nhịp rơi theo độ khó/Level. |
| **Giữ phím liên tục (DAS / ARR)** | ✅ Đã có | `IsKeyDown()` + DAS `0.17s`, ARR `0.045s`; Soft Drop `0.045s`. |
| **Wall Kick đơn giản** | ✅ Đã có | Thử lệch ngang 1–2 ô và lên trên 1–2 ô; chưa dùng bảng SRS chuẩn. |

### 3.3. Sảnh chờ & Tạm dừng / Tiếp tục (`Pause / Resume`)

- **Đã có Pause/Resume:** `Esc`/`P`/`F1` đổi cờ `Game::paused`; khi tạm dừng, game không nhận phím điều khiển và không gọi `MoveBlockDown()`, nhạc nền tạm dừng, bộ đếm rơi được đặt lại. Menu Pause có icon Play, Retry, Sound, Shake và Menu. Sound/Shake hiện gạch chéo khi tắt. Shake là rung hình ngắn sau Hard Drop hoặc xóa hàng, không phải rung thiết bị.
- **Đã có sảnh chờ:** mở game thấy tên game, hướng dẫn phím; nhấn `Enter` để bắt đầu. Nhạc nền tạm dừng khi ở sảnh chờ.
- **Đã có chọn độ khó:** bấm chuột vào ba ô và nút `START`, hoặc dùng `←`/`→`, `1`/`2`/`3`, `Enter`. Icon Menu trong Pause hoặc `F2` trở về sảnh chờ. Trong lúc chơi không hiện nút Retry/Sound; khi Game Over menu icon hiện lại. Chưa có màn hình chọn chế độ chơi.

### 3.4. Chế độ chơi & Độ khó (`Dễ / Trung bình / Khó`)

- **Trên nhánh này:** vẫn là chơi đơn, có ba mức tốc độ ban đầu: Easy `0.7s/ô` (giữ tốc độ cũ), Normal `0.5s/ô`, Hard `0.3s/ô`.
- `Level = 1 + floor(linesCleared / 10)`. Mỗi Level nhân nhịp rơi với `0.85`, nhanh nhất `0.08s/ô`; chơi lại đặt Level về 1 và giữ độ khó cũ.

### 3.5. Bảng điểm cao (`High Score`) & Bảng xếp hạng

- `ScoreStore` đọc `data/highscores.txt` lúc mở game, bỏ qua dòng sai định dạng, ghi ván có điểm dương khi Game Over. Mỗi dòng gồm điểm, số hàng, độ khó, thời điểm Unix và tên profile. Dữ liệu bốn cột cũ vẫn được đọc thành tên `ANON`.
- Trong ván chỉ hiển thị biểu tượng vương miện và điểm cao của profile đang chọn. Nút `HIGHSCORES` ở menu mở màn Top 10 chung hoặc theo độ khó, có tên, điểm, số hàng và ngày; bấm `BACK TO MENU` để trở lại. Nếu ghi file lỗi, Game Over hiện `SAVE FAILED`. Thoát bằng `F2` trước Game Over không ghi ván đang chơi.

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

### 3.7. Đổi màu/hình dạng khối theo điểm, Đổi giao diện & Hiệu ứng Particle

- **Đổi màu khối theo mốc điểm:**
  - Sau các mốc điểm do nhóm chọn, chuyển sang bảng màu mới nhưng vẫn giữ mỗi loại khối dễ phân biệt. Đây là đề xuất hình ảnh, chưa có trong code.
- **Đổi hình dạng khối theo mức điểm:**
  - Nhờ thiết kế kế thừa từ `Block` (`src/Block.h`, `src/Blocks.cpp`), có thể tạo thêm các lớp khối mở rộng (khối 5 ô Pentomino, khối dấu `+`, khối chữ `U`, khối `3×3`...) và mở khóa dần trong `Game::GetAllBlocks()` khi `score` vượt ngưỡng (ví dụ `> 1000`, `> 3000`).
- **Đổi giao diện (Theme) theo màn / điểm:**
  - Tách bảng màu trong `src/colors.cpp` thành `Theme` (Neon, Pastel, Retro Classic) thay vì `const Color` toàn cục để chuyển theme tức thì khi lên cấp.
- **Hiệu ứng Particle (khuyến khích trong đồ án SS004):**
  - Đã có chớp sáng hàng xóa, điểm cộng nổi ngắn và rung hình ngắn có thể bật/tắt sau Hard Drop hoặc xóa hàng. Hard Drop dùng asset PNG tia sét do người dùng cung cấp, chuyển sang thang xám lúc nạp để tô theo màu khối; bấm ô `FX` hoặc `F4` cho xem trắng/xám. Asset quét xuống điểm đáp trong 0,20 giây, các ô đáp lóe theo màu khối vừa rơi; xóa hàng chớp trên các ô hàng vừa xóa. Hard Drop đã có tiếng sét và va chạm riêng. Nhãn menu/HUD căn theo kích thước font và tự giảm cỡ để không tràn khung. Nếu muốn mở rộng, tạo struct/class `Particle` cho hạt vỡ màu sắc.
  - Chế độ `FX TEST` mở từ sảnh chờ: mỗi lượt một khối, có nút `DROP` để thử riêng, giữ `Space` hoặc bật `AUTO DROP` để thả liên tục. Khối ẩn sau cú thả; khối kế tiếp trong chuỗi L/J/I/O/S/T/Z hiện sau 0,45 giây và tự thả sau khoảng nghỉ 0,28 giây. Bảng chơi luôn trống, không tăng điểm hay ghi High Score. Có nút đổi màu thử và về menu.

### 3.8. Chế độ nhiều người chơi (`Multiplayer`)

**Đã cài đặt: TWO PLAYERS (Local 2P, nhánh `feat/AI-for-Game`)**

- `TwoPlayerMatch` kế thừa `VersusMatch` (cùng lớp cơ sở với `AIMatch`): khác biệt duy nhất là bàn phải do bàn phím điều khiển thay vì `AIPlayer`.
- `ControlScheme` gán bộ phím riêng cho từng `Game` (một hành động có thể nhiều phím); khi có bộ phím riêng, `Game` bỏ qua phím trong Settings và phím dự phòng WASD.

| Người chơi | Di chuyển | Xoay | Rơi tức thì |
|---|---|---|---|
| P1 (bàn trái) | `←` `→` `↓` | `↑` | `Command` (macOS) / `Ctrl` (Windows, Linux), trái hoặc phải |
| P2 (bàn phải) | `A` `D` `S` | `W` | `Space` |

- Hold và xoay ngược bị tắt ở chế độ 2 người. `Esc`/`F1` tạm dừng (Resume / Restart / Main Menu); màn kết quả chỉ nhận `Enter` hoặc chuột để `Space` của P2 không bấm nhầm Rematch.
- Chọn TWO PLAYERS sẽ mở màn hướng dẫn phím của P1 và P2 cùng luật trận đấu; bấm START (`Enter`) để vào trận, `Esc` để quay lại. Không có bước chọn độ khó: tốc độ gốc là Medium, hai bàn dùng chung level tốc độ bằng level cao nhất của hai người. Luật hàng rác giống PLAY VS AI. Ván 2 người không ghi vào High Score; chỉ bàn P1 phát âm thanh.

**Chưa làm:**

- **Phương án cục bộ (Local 2P trên cùng máy — khả thi nhất):**
  - Cần thiết kế lại bộ phím riêng cho mỗi người chơi; hiện `Shift` đã dùng cho Hold và `Enter` dùng để bắt đầu/chơi lại.
  - Chia sẻ chung kiến trúc 2 thực thể `Game` cạnh nhau giống chế độ AI; khi một bên xóa từ 2 hàng trở lên sẽ đẩy thêm **hàng rác (garbage lines)** có 1 ô trống sang bảng của đối thủ.
- **Phương án qua mạng (LAN/Online):** Đánh giá độ khó **cao** (cần đồng bộ trạng thái socket, xử lý độ trễ), xếp vào giai đoạn cuối cùng nếu còn thời gian.

---

### 3.6.1. Đã cài đặt: PLAY VS AI (nhánh `feat/AI-for-Game`)

| Lớp | Vai trò |
|---|---|
| `RotationSystem` | Bảng SRS dùng chung cho người chơi (`Game::RotateBlock`) và AI, nên vị trí AI tính trước trùng với vị trí khối thật. |
| `Grid::CanPlace()` | Quy tắc va chạm duy nhất (cho phép khối nhô trên đỉnh lưới). Sửa lỗi AI bỏ qua khối I dựng đứng và lỗi khối I dựng đứng vừa sinh không dịch ngang được. |
| `TetrisAI` | Heuristic Search: duyệt mọi vị trí (xoay + dịch) tới được, mô phỏng thả và chấm điểm `-0.51·Height + 0.76·Lines − 0.36·Holes − 0.18·Bumpiness`; vị trí làm tràn đỉnh bị phạt nặng. |
| `AIPlayer` | Thực thi nước đi bằng đúng thao tác của người chơi theo nhịp từng độ khó, kiểm tra lại trạng thái thật mỗi bước, tính lại khi bị chặn. |
| `VersusMatch` (lớp cơ sở trừu tượng) | Hai bàn chơi, trọng lực mỗi bàn, trao đổi hàng rác, thắng/thua, tạm dừng. Lớp con `AIMatch` cho bàn phải do `AIPlayer` điều khiển. |

- **Độ khó** (chọn trên màn hình độ khó dùng chung với 1P; đồng thời quyết định tốc độ rơi của cả hai bàn):
  - *Easy:* xét 1 khối, cộng nhiễu ngẫu nhiên ±1.2 vào điểm đánh giá, suy nghĩ 0.45s, mỗi thao tác 0.16s, Soft Drop.
  - *Medium:* xét 1 khối (greedy), 0.25s / 0.09s, Hard Drop.
  - *Hard:* xét 2 khối (hiện tại + Next, 2-ply lookahead), 0.10s / 0.045s, Hard Drop.
- **Hàng rác:** xóa 2/3/4 hàng gửi 1/2/4 hàng; T-Spin gửi 2 hàng mỗi hàng xóa. Tấn công trước hết hủy rác đang chờ; rác chèn vào khi khối khóa mà không xóa hàng, chừa một ô trống ngẫu nhiên.
- **Cửa sổ** `920 × 680`: HUD người chơi (Hold, Next, Score/Lines/Sent/Incoming) — bàn người — bàn máy — HUD máy. `Esc`/`P`/`F1` tạm dừng (Resume / Restart / Main Menu); kết thúc hiện YOU WIN / CPU WINS, thời gian, điểm và nút Rematch. Ván đấu với máy không ghi vào High Score.
- `Game(false)` tạo bàn chơi không mở thiết bị âm thanh, cho phép hai đối tượng `Game` cùng tồn tại.

## 4. Đánh giá kiến trúc OOP hiện tại & Các điểm cần chuẩn hóa trước khi mở rộng

Kiến trúc hiện tại (`Position` → `Block`/`L..ZBlock` + `Grid` → `Game` → `main`) đã tách bạch vai trò các lớp rất tốt, tuy nhiên cần xử lý một số **nợ kỹ thuật (technical debt)** nhỏ sau đây trước khi code các tính năng mở rộng:

| STT | Vị trí trong code | Vấn đề hiện tại | Hướng chuẩn hóa đề xuất |
|:---:|---|---|---|
| 1 | `src/Game.h` | Đang `#include "Blocks.cpp"` trực tiếp trong file header | Tách khai báo ra `Blocks.h` và phần cài đặt sang `Blocks.cpp` theo chuẩn C++. |
| 2 | `src/Game.cpp` & `src/Grid.cpp` | Tọa độ vẽ lưới bị hardcode `11, 11` ở nhiều nơi | Truyền `offsetX, offsetY` vào constructor `Grid` và `Game` để tái sử dụng cho chế độ 2 màn hình (AI / 2P). |
| 3 | `src/main.cpp` | Bộ đếm thời gian rơi và UI vẫn nằm trong `main()` | Cân nhắc tách UI sang `UIRenderer` khi mở rộng chế độ chơi. |
| 4 | `src/Grid.h` | Khai báo mảng `int grid[20][20]` trong khi chỉ dùng `20 × 10` | Thu gọn về `grid[20][10]` (hoặc `std::array<std::array<int, 10>, 20>`) cho khớp kích thước thực tế. |
| 5 | `src/colors.h` / `colors.cpp` | `colors.h` khai báo `darkGray`, `colors.cpp` định nghĩa `darkGrey` | Thống nhất lại tên biến `darkGrey` (hoặc `darkGray`) giữa `.h` và `.cpp`. |

---

## 5. Phân loại công việc và thứ tự nên làm

Các ý tưởng trong trao đổi nhóm được xếp theo phần người chơi thấy được. Hai mục đầu — sảnh chờ và hiệu ứng xóa hàng — đã được làm ở mức cơ bản; các mục sau vẫn là đề xuất, chưa phải tính năng đã có.

| Khâu | Đã có | Nên làm tiếp | Ưu tiên |
|---|---|---|:---:|
| **Gameplay** | 7 khối, Soft/Hard Drop, Pause, Ghost Piece, Hold, wall kick, giữ phím | Nếu cần chuẩn thi đấu: bảng SRS chuẩn, khóa khối có độ trễ | 2 |
| **Trải nghiệm** | Chọn Easy/Normal/Hard, Level tăng tốc, `M` tắt tiếng; hiệu ứng xóa hàng | Điều chỉnh âm lượng riêng nhạc/SFX, xem lại nhịp tăng tốc khi playtest | 2 |
| **Điểm & lưu trữ** | Vương miện + điểm cao trong ván; Top 10 ở menu | Tên người chơi và lọc bảng điểm theo độ khó nếu nhóm cần | 2 |
| **Chế độ chơi** | Chơi một mình | Chơi với máy (AI), rồi 2 người trên hai bàn chơi cùng máy; chơi qua mạng để sau | 3 |
| **Hình ảnh sáng tạo** | Màu cố định cho 7 khối, hiệu ứng xóa hàng cơ bản | Đổi màu khối theo mốc điểm, Theme, Particle; cân nhắc khối hình dạng mới | 4 |

**Việc cần chuẩn bị trước chế độ hai bàn:** tách `Blocks.h`, bỏ tọa độ vẽ cố định trong `Grid`/`Game`, sửa `grid[20][20]` thành đúng `20 × 10`. Ưu tiên này giúp AI và chơi 2 người dùng lại cùng luật chơi, tránh sao chép code.

---

## 6. Ghi chú

- Tài liệu này bám sát mã nguồn đi cùng tài liệu và lộ trình đồ án môn **SS004**.
- Mỗi tính năng mới nên phát triển trên nhánh Git riêng (`feature/<ten-tinh-nang>`) trước khi merge vào `main` để đảm bảo quy trình làm việc nhóm.


## Cập nhật trên nhánh `codex/player-settings-srs-audio` (chưa merge main)

| Hạng mục | Trạng thái | Ghi chú |
|---|---|---|
| Profile tên và Top 10 theo độ khó | Đã cài đặt, cần playtest UI | Lưu tên trước START; mỗi tên có điểm cao riêng, giữ 10 bản ghi/profile/độ khó; menu có ALL/EASY/NORMAL/HARD |
| Đổi phím từ Settings | Đã cài đặt, cần thử với UniKey/EVKey | 7 action, lưu file cục bộ, chặn trùng/phím menu, Reset Keys |
| Music/SFX/Shake và nhạc CC0 | Đã cài đặt, cần nghe trực tiếp | Hai track CC0, click tự tổng hợp; Settings giữ trạng thái qua khởi động |
| Popup, sét và va chạm | Đã cài đặt, cần nghe trong ván | Pop khi mở menu; sét + va chạm khi Hard Drop; va chạm nhẹ khi khối tự khóa; SFX có thể tắt |
| Xoay SRS và lock delay | Đã cài đặt, cần playtest cảm giác | Xoay CW theo bảng SRS; 0,5 giây, tối đa 15 lần reset |

Nguồn bảng kick: [TetrisWiki SRS](https://tetris.wiki/SRS). Lock delay chọn theo [TetrisWiki Guideline](https://tetris.wiki/Tetris_Guideline). Đây là implementation riêng của đồ án, không tự nhận tuân thủ toàn bộ Guideline.

### Điều chỉnh profile và hiệu ứng đáp đất

Ô tên ở sảnh chờ có placeholder `EX: BINH`; bấm để nhập với con trỏ nhấp nháy, rồi SAVE hoặc Enter. Phải lưu tên trước khi START. Tên chuẩn hóa chữ hoa, tối đa 12 ký tự ASCII; cùng tên dùng lại profile cũ, tên khác tạo profile điểm cao riêng. `data/player.txt` giữ profile đang chọn, `data/highscores.txt` giữ tối đa 10 ván mỗi profile và độ khó; bảng xếp hạng vẫn hiển thị Top 10 chung hoặc theo độ khó. Game Over tự lưu điểm, không hỏi tên lần nữa.

Hiệu ứng chớp/rung tại ô đáp dùng màu của khối vừa khóa, cả khi Hard Drop và khi chạm đáy theo trọng lực/Soft Drop. Xóa hàng vẫn tăng cường độ rung, nhưng màu lấy từ khối tạo ra lượt xóa.

### Âm thanh và gói Windows portable

SFX bổ sung lấy từ các nguồn CC0 ghi trong `Sounds/ASSET_SOURCES.md`. Menu/Pause phát `menu_popup.ogg`; Hard Drop phát `hard_drop_lightning.wav` (đoạn 0,55 giây) và `block_land.wav`; khối tự khóa phát `block_land.wav`. Công tắc SFX trong Settings tắt cả ba. `scripts/package-windows.ps1` build và tạo `build/Tetris-Windows-Portable.zip` gồm EXE, DLL và toàn bộ asset cần để chơi trên máy Windows khác.
