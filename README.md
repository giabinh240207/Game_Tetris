# 🎮 Game Tetris (OOP C++ & Raylib)

> Trò chơi xếp gạch **Tetris** kinh điển được thiết kế lại hoàn toàn theo hướng **Lập trình hướng đối tượng (OOP)** bằng **C++17** và thư viện đồ họa/âm thanh **Raylib** — Đồ án môn học **SS004** (UIT).

---

## 📑 Mục lục

- [1. Giới thiệu tổng quan & Tính năng](#1-giới-thiệu-tổng-quan--tính-năng)
- [2. Các yếu tố kỹ thuật & Kiến trúc OOP](#2-các-yếu-tố-kỹ-thuật--kiến-trúc-oop)
- [3. Cấu trúc thư mục & File dự án](#3-cấu-trúc-thư-mục--file-dự-án)
- [4. Hướng dẫn cài đặt & Build trên máy khác](#4-hướng-dẫn-cài-đặt--build-trên-máy-khác)
- [5. Hướng dẫn chơi game](#5-hướng-dẫn-chơi-game)
- [6. Tài liệu kỹ thuật liên quan & Giấy phép](#6-tài-liệu-kỹ-thuật-liên-quan--giấy-phép)

---

## 1. Giới thiệu tổng quan & Tính năng

**Tetris** là tựa game giải đố kinh điển, nơi người chơi điều khiển 7 loại khối **Tetromino** rơi từ trên xuống, di chuyển và xoay sao cho lấp đầy các hàng ngang trên lưới `20 × 10` để ghi điểm và giữ ván chơi lâu nhất có thể.

### Tính năng đã cài đặt trong mã nguồn hiện tại
- **Lưới chơi `20 × 10` (`30 × 30` px/ô)** với giao diện đồ họa `700 × 620` px chạy mượt ở `60 FPS`, sử dụng font pixel `Font/monogram.ttf`.
- **7 loại khối Tetromino chuẩn** (`I`, `J`, `L`, `O`, `S`, `Z`, `T`) với bảng màu riêng biệt và **cơ chế sinh khối ngẫu nhiên 7-Bag** (đảm bảo đủ 7 khối mới lặp vòng).
- **Xoay SRS hai chiều** với 5 vị trí thử riêng cho khối I và nhóm J/L/S/T/Z; O không xoay. Sau khi chạm đáy có 0,5 giây để chỉnh vị trí (tối đa 15 lần đặt lại thời gian); Hard Drop vẫn khóa ngay.
- **Xem trước khối tiếp theo (`Next`)** được căn giữa tự động trong khung riêng.
- **Xóa hàng đầy & dồn hàng trên xuống** trong một lần quét, kèm **tính điểm liên tục** (xóa 1/2/3/4 hàng, Soft Drop và Hard Drop).
- **Âm thanh cơ bản** gồm hai nhạc nền chiptune CC0 (`Sounds/*.ogg`) và hiệu ứng xoay khối (`Sounds/rotate.mp3`), xóa hàng (`Sounds/clear.mp3`).
- **Màn hình Game Over** tự lưu điểm cho profile đang chọn; chơi lại bằng phím `Enter`; **Hard Drop** bằng `Space` và **Pause/Resume** bằng `P` hoặc `F1`.
- **Sảnh chờ:** nhập và lưu tên trước khi chơi; ô tên có ví dụ `EX: BINH`, con trỏ khi bấm vào. Mỗi tên là một profile điểm cao riêng. Nhấn `Enter` để bắt đầu sau khi lưu tên; nhạc nền chỉ chạy khi vào ván.
- **Gameplay mở rộng:** Ghost Piece báo vị trí đáp, Hold bằng phím mặc định `C` (một lần mỗi khối), xoay sát tường bằng wall kick, giữ phím để di chuyển/rơi liên tục.
- **Phản hồi khi khối đáp và xóa hàng:** Hard Drop tạo tia sét từ asset theo màu khối lao xuống Ghost Piece; lóe và rung theo màu khối khi khối đáp, kể cả khi chạm đáy tự nhiên. Hàng vừa xóa chớp sáng ngắn và hiện điểm nhận được. Bấm ô `FX` hoặc `F4` để thử màu sét theo khối / trắng / xám.
- **FX TEST:** nút riêng ở sảnh chờ để thử Hard Drop liên tục. Giữ `Space` hoặc bật nút `AUTO DROP` để lặp tự động; có thể bấm `DROP` từng lần. Khối biến mất sau khi thả, khối kế tiếp xuất hiện theo thứ tự L/J/I/O/S/T/Z. Không có trọng lực, khóa khối, điểm hay lưu High Score trong chế độ này.
- **Độ khó và Level:** bấm chuột chọn `EASY / NORMAL / HARD` ở sảnh chờ hoặc dùng phím; mỗi 10 hàng xóa tăng một Level và tăng tốc rơi.
- **Điểm cao:** chọn profile tên tối đa 12 ký tự trước khi vào ván; Game Over tự lưu điểm theo profile đó. `HIGHSCORES` trong menu có Top 10 chung hoặc theo Easy/Normal/Hard; dữ liệu 4 cột cũ vẫn đọc được với tên `ANON`. Trong ván chỉ có vương miện và điểm cao của profile đang chơi.
- **Settings (bánh răng):** đổi 8 phím gameplay bằng chuột và phím mới, lưu vào `data/settings.txt`; bật/tắt riêng nhạc, SFX và rung; chuyển giữa hai bản nhạc chiptune CC0. Nút trong Pause vẫn bật/tắt âm thanh và rung. Menu có tiếng click tự tạo cho nút bấm.
- **SFX mới:** mở menu phát tiếng pop, Hard Drop phát tiếng sét ngắn kèm va chạm, còn khối tự khóa phát tiếng va chạm. Tất cả theo công tắc SFX trong Settings.
- **HOW TO PLAY:** bấm nút ở sảnh chờ để xem bốn bài tự phát và lặp lại: Controls, T-Spin Single, Combo hai lượt, Back-to-Back hai lần Tetris. Bấm chuột đổi bài; màn hình hiện chuỗi phím theo Settings, khối tự thao tác bằng logic game thật, điểm và hiệu ứng tương ứng. Điểm thưởng và tên kỹ thuật hiện ở giữa bảng chơi. Điểm demo không lưu vào bảng điểm. Sáu tiếng pixel riêng cho bài hướng dẫn được tạo bằng `scripts/generate-tutorial-sounds.py`. Nhấn `Esc` trong HOW TO PLAY, FX TEST, Settings hoặc Highscores sẽ trở về menu chính; chỉ `Esc` ở menu chính mới thoát ứng dụng.

### Định hướng mở rộng tiếp theo
- **Chơi với máy (PLAY VS AI):** hai bàn cạnh nhau, máy dùng Heuristic Search với 3 độ khó (Easy nhiễu ngẫu nhiên, Medium greedy, Hard nhìn trước khối Next), có trao đổi hàng rác. Chi tiết tại [doc/Feature.md](doc/Feature.md) mục 3.6.1.
- **Hai người chơi (TWO PLAYERS):** hai bàn cạnh nhau trên cùng bàn phím, có trao đổi hàng rác. P1: `←` `→` `↓` di chuyển, `↑` xoay, `Command` (macOS) / `Ctrl` (Windows) rơi tức thì. P2: `A` `D` `S` di chuyển, `W` xoay, `Space` rơi tức thì. `Esc` tạm dừng.
- Việc cần làm tiếp: **đổi màu khối theo mốc điểm / Theme / Particle** và **chơi qua mạng**.
- Chi tiết đối chiếu tiến độ và lộ trình xem tại [doc/Feature.md](doc/Feature.md).

---

## 2. Các yếu tố kỹ thuật & Kiến trúc OOP

### Công nghệ & Thư viện sử dụng

| Thành phần | Công nghệ / Thông số |
|---|---|
| Ngôn ngữ | **C++17** (`clang++` / `g++`) |
| Thư viện đồ họa & âm thanh | **Raylib** (OpenGL + GLFW + AudioDevice; đã kiểm thử với Raylib `6.2`) |
| Build system | **GNU Make** ([Makefile](Makefile) tự nhận diện macOS Intel `/usr/local` & Apple Silicon `/opt/homebrew`) |
| Môi trường IDE | **Visual Studio Code** (IntelliSense, Build Tasks, LLDB Debug cấu hình sẵn trong `.vscode/`) |
| Tài nguyên | Font TTF (`Font/monogram.ttf`), âm thanh MP3 (`Sounds/`) |

### Thiết kế hướng đối tượng (OOP)

| Lớp / Module | File | Trách nhiệm chính |
|---|---|---|
| `Position` | `src/position.h`, `src/position.cpp` | Đóng gói tọa độ lưới `(row, col)` cho từng ô vuông nhỏ của khối. |
| `Block` | `src/Block.h`, `src/Block.cpp` | Lớp cơ sở trừu tượng hóa khối: lưu `id`, ma trận trạng thái xoay `map<int, vector<Position>>`, `rotationState`, vị trí dịch chuyển `(rowOffset, colOffset)` và các phương thức `Draw()`, `Move()`, `Rotate()`, `UndoRotation()`, `GetCellPosition()`. |
| `LBlock`..`ZBlock` | `src/Blocks.cpp` | 7 lớp con **kế thừa** từ `Block`, định nghĩa tọa độ 4 trạng thái xoay (`OBlock` 1 trạng thái) và vị trí spawn riêng cho từng khối. |
| `Grid` | `src/Grid.h`, `src/Grid.cpp` | Quản lý bảng chơi `20 × 10`: khởi tạo lưới, vẽ ô, kiểm tra biên (`IsCellOutside`), kiểm tra ô trống (`IsCellEmpty`), xóa hàng đầy và dồn hàng (`ClearFullRows`). |
| `Game` | `src/Game.h`, `src/Game.cpp` | Bộ điều phối trung tâm (**Composition** sở hữu `Grid` và `Block`): sinh khối 7-Bag, xử lý bàn phím, kiểm tra va chạm, khóa khối, tính điểm, reset ván chơi và quản lý vòng đời âm thanh (**RAII**). |
| `ScoreStore` | `src/ScoreStore.h`, `src/ScoreStore.cpp` | Đọc và lưu điểm theo profile/độ khó; hiển thị Top 10 chung hoặc theo độ khó. |
| `PlayerProfile` | `src/PlayerProfile.h`, `src/PlayerProfile.cpp` | Chuẩn hóa và lưu tên profile đang chọn. |
| `colors` | `src/colors.h`, `src/colors.cpp` | Bảng màu RGBA chuẩn hóa và hàm `GetCellColors()` ánh xạ theo chỉ số `0..7`. |

### Kỹ thuật lập trình nổi bật trong mã nguồn
- **Game Loop tách nhịp rơi (`60 FPS` + `EventTriggered`):** Cửa sổ vẽ và nhận phím liên tục ở `60 FPS`; nhịp rơi lấy từ độ khó và Level (`0.7/0.5/0.3s` ban đầu, nhân `0.85` mỗi Level, tối thiểu `0.08s`).
- **Thuật toán 7-Bag với `std::mt19937`:** Sinh số ngẫu nhiên chất lượng cao từ `random_device`, rút dần từng khối khỏi vector túi 7 khối rồi mới nạp lại.
- **Cắt vùng vẽ (`BeginScissorMode`):** Giới hạn vùng vẽ lưới đúng `300 × 600` px tại `(11, 11)` để khi khối xuất hiện hoặc tràn lên đỉnh lúc Game Over không vẽ đè ra ngoài khung.
- **Xóa và dồn hàng 1 lượt (`O(R × C)`):** `Grid::ClearFullRows()` duyệt từ đáy lên đỉnh, vừa đếm số hàng đã xóa vừa dồn trực tiếp các hàng chưa đầy xuống đúng `completed` bậc.
- **Quản lý tài nguyên âm thanh theo RAII:** Mở thiết bị và nạp `Music` / `Sound` trong `Game::Game()`, tự động `Unload*` và `CloseAudioDevice()` trong `Game::~Game()`.

---

## 3. Cấu trúc thư mục & File dự án

```text
Game_Tetris/
├── .vscode/                     # Cấu hình VS Code (IntelliSense, Build, Debug LLDB)
│   ├── c_cpp_properties.json
│   ├── extensions.json
│   ├── launch.json
│   ├── settings.json
│   └── tasks.json
├── Font/
│   └── monogram.ttf             # Font pixel hiển thị Score, Next, GAME OVER
├── Sounds/
│   ├── clear.mp3                # Hiệu ứng âm thanh khi xóa hàng
│   ├── crazy_chiptune.ogg       # Nhạc nền CC0, lựa chọn 1
│   ├── overworld_chiptune.ogg   # Nhạc nền CC0, lựa chọn 2
│   ├── menu_click.wav           # Tiếng click do dự án tự tổng hợp
│   ├── menu_popup.ogg           # Mở menu/pause (CC0)
│   ├── hard_drop_lightning.wav  # Sét khi Hard Drop (CC0, đã cắt ngắn)
│   ├── block_land.wav           # Va chạm khi khóa khối (CC0)
│   ├── ASSET_SOURCES.md         # Nguồn và giấy phép âm thanh
│   └── rotate.mp3               # Hiệu ứng âm thanh khi xoay khối
├── doc/
│   ├── Feature.md               # Đặc tả tính năng Core/Extended & đối chiếu code
│   └── Steps_to_development_Tetris.md  # Tài liệu kỹ thuật 12 bước & sơ đồ lớp OOP
├── src/
│   ├── main.cpp                 # Điểm vào chương trình, Game Loop & vẽ UI khung phụ
│   ├── Game.h / Game.cpp        # Lớp điều phối chính (logic, input, điểm, âm thanh)
│   ├── ScoreStore.h / ScoreStore.cpp # Lưu bảng điểm cao cục bộ
│   ├── Settings.h / Settings.cpp # Lưu phím và tùy chọn âm thanh/rung
│   ├── PlayerProfile.h / PlayerProfile.cpp # Lưu profile đang chọn
│   ├── Grid.h / Grid.cpp        # Lớp lưới chơi 20x10 & xử lý xóa hàng
│   ├── Block.h / Block.cpp      # Lớp cơ sở cho khối Tetromino
│   ├── Blocks.cpp               # 7 lớp khối kế thừa (L, J, I, O, S, T, Z)
│   ├── position.h / position.cpp# Lớp tọa độ ô (row, col)
│   └── colors.h / colors.cpp    # Định nghĩa bảng màu RGBA
├── .gitignore                   # Bỏ qua build/, *.o, *.d, *.dSYM/, *.pdf, .DS_Store
├── LICENSE                      # Giấy phép MIT
├── Makefile                     # Cấu hình biên dịch C++17 + Raylib bằng Make
└── README.md                    # Tài liệu tổng quan, hướng dẫn build & chơi game
```

---

## 4. Hướng dẫn cài đặt & Build trên máy khác

### Yêu cầu chung
- **Git** để clone mã nguồn.
- **Trình biên dịch C++17:** `clang++` (macOS) hoặc `g++` (Windows MinGW-w64 / Linux).
- **Thư viện Raylib** (khuyên dùng phiên bản `5.0` trở lên; dự án đã kiểm thử ổn định với `6.2`).

```bash
git clone https://github.com/giabinh240207/Game_Tetris.git
cd Game_Tetris
```

> ⚠️ **Lưu ý quan trọng khi chạy:** Luôn chạy file thực thi từ **thư mục gốc của dự án** (`Game_Tetris/`) để game nạp đúng đường dẫn tương đối `Font/monogram.ttf` và `Sounds/`.

---

### 4.1. Trên macOS (Intel `x86_64` & Apple Silicon `arm64`)

1. **Cài đặt công cụ biên dịch (nếu chưa có):**
   ```bash
   xcode-select --install
   ```
2. **Cài đặt Raylib:**
   - **Cách nhanh (macOS mới còn hỗ trợ Homebrew bottle):**
     ```bash
     brew install raylib
     ```
   - **Nếu máy chạy macOS cũ (như macOS 12 Monterey) không có bottle `cmake`:** Biên dịch trực tiếp thư viện tĩnh từ mã nguồn chính thức `raysan5/raylib` bằng `make` (~15 giây):
     ```bash
     git clone --depth 1 --branch 6.2 https://github.com/raysan5/raylib.git /tmp/raylib-build
     make -C /tmp/raylib-build/src PLATFORM=PLATFORM_DESKTOP RAYLIB_LIBTYPE=STATIC -j4
     mkdir -p /usr/local/include /usr/local/lib
     cp /tmp/raylib-build/src/{raylib.h,raymath.h,rlgl.h} /usr/local/include/
     cp /tmp/raylib-build/src/libraylib.a /usr/local/lib/
     rm -rf /tmp/raylib-build
     ```
3. **Biên dịch và chạy bằng `Makefile`:**
   ```bash
   make run        # Biên dịch (bản debug) và mở cửa sổ game ngay
   make debug      # Chỉ biên dịch với ký hiệu debug (-g -O0) -> build/tetris
   make release    # Biên dịch tối ưu (-O2) -> build/tetris
   make clean      # Xóa thư mục build/
   ```
4. **Hoặc dùng trực tiếp trong Visual Studio Code:**
   - Cài extension được gợi ý: **C/C++ (`ms-vscode.cpptools`)** (xem `.vscode/extensions.json`).
   - Build nhanh: nhấn **`Cmd + Shift + B`** (chạy task `Build Tetris`).
   - Chạy & Debug với LLDB: nhấn **`F5`**.
   - Hoặc bấm nút **▶ (Run Code)** nếu có extension Code Runner (`.vscode/settings.json` đã trỏ sẵn sang `make run`).

---

### 4.2. Trên Windows (MSYS2 / MinGW-w64)

1. Tải và cài đặt **MSYS2**, sau đó mở terminal **MSYS2 UCRT64** và cài `gcc` + `raylib`:
   ```bash
   pacman -Syu
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-raylib
   ```
2. Mở terminal tại thư mục gốc `Game_Tetris/` và biên dịch (liệt kê các file `.cpp` trừ `Blocks.cpp` vì `Game.h` đang `#include "Blocks.cpp"`). Trên PowerShell, chạy `./scripts/build-windows.ps1`; script đóng bản game cũ, build vào **một tên cố định** `build/tetris.exe` và chép DLL cần thiết. Hoặc dùng lệnh thủ công trong MSYS2 UCRT64:
   ```bash
   mkdir -p build
   g++ -std=c++17 src/main.cpp src/Game.cpp src/Grid.cpp src/Block.cpp src/ScoreStore.cpp src/Settings.cpp src/PlayerProfile.cpp src/colors.cpp src/position.cpp -Isrc -o build/tetris.exe -lraylib -lopengl32 -lgdi32 -lwinmm
   ./build/tetris.exe
   ```
   *(Hoặc dùng bộ cài Raylib chính thức từ raylib.com cho Notepad++ / MinGW nếu không dùng MSYS2.)*

3. Để tạo bản chơi trên máy Windows khác, chạy `./scripts/package-windows.ps1`. File `build/Tetris-Windows-Portable.zip` chứa `tetris.exe`, DLL, font, hình và âm thanh. Giải nén **toàn bộ ZIP** rồi mở `Start-Game.bat` hoặc `tetris.exe` trong thư mục vừa giải nén; không chạy riêng file EXE.

---

### 4.3. Trên Linux (Ubuntu / Debian)

1. Cài đặt công cụ biên dịch và `raylib` (hoặc các thư viện phụ thuộc X11/OpenGL nếu build từ nguồn):
   ```bash
   sudo apt update
   sudo apt install -y build-essential git libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev
   ```
   - Nếu distro hỗ trợ gói sẵn: `sudo apt install -y libraylib-dev`.
   - Nếu chưa có gói sẵn, build từ nguồn tương tự macOS:
     ```bash
     git clone --depth 1 --branch 6.2 https://github.com/raysan5/raylib.git /tmp/raylib-build
     make -C /tmp/raylib-build/src PLATFORM=PLATFORM_DESKTOP -j$(nproc)
     sudo make -C /tmp/raylib-build/src install
     sudo ldconfig
     rm -rf /tmp/raylib-build
     ```
2. Biên dịch và chạy từ thư mục gốc `Game_Tetris/`:
   ```bash
   mkdir -p build
   g++ -std=c++17 src/main.cpp src/Game.cpp src/Grid.cpp src/Block.cpp src/ScoreStore.cpp src/Settings.cpp src/PlayerProfile.cpp src/colors.cpp src/position.cpp -Isrc -o build/tetris -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
   ./build/tetris
   ```

---

## 5. Hướng dẫn chơi game

### 5.1. Mục tiêu & Luật chơi
- Khi mở game, nhấn `Enter` ở sảnh chờ để bắt đầu ván đầu tiên.
- Các khối **Tetromino** lần lượt xuất hiện ở đỉnh bảng chơi `20 × 10` và rơi xuống theo thời gian.
- Người chơi di chuyển trái/phải, xoay khối hoặc tăng tốc rơi để lấp đầy các hàng ngang.
- Khi một hoặc nhiều hàng ngang được lấp kín, các hàng đó tự động biến mất, các khối phía trên rơi xuống và người chơi được cộng điểm.
- Trò chơi kết thúc (**GAME OVER**) khi các khối xếp chồng lên đỉnh bảng khiến khối tiếp theo không còn chỗ để xuất hiện.

### 5.2. Bảy loại khối Tetromino (`src/Blocks.cpp`, `src/colors.cpp`)

| `id` | Khối | Màu sắc | Đặc điểm |
|:---:|:---:|---|---|
| `1` | **L** | Cam (`orange`) | 4 hướng xoay, dùng lấp góc hoặc tạo bậc. |
| `2` | **J** | Xanh dương (`blue`) | 4 hướng xoay, đối xứng ngược với khối L. |
| `3` | **I** | Xanh lơ (`cyan`) | Thanh thẳng 4 ô, quan trọng để xóa nhiều hàng cùng lúc. |
| `4` | **O** | Vàng (`yellow`) | Hình vuông `2 × 2`, giữ nguyên hình dạng khi xoay. |
| `5` | **S** | Xanh lá (`green`) | 4 hướng xoay, phù hợp bề mặt lệch bậc. |
| `6` | **T** | Tím (`magenta`) | 4 hướng xoay, rất linh hoạt để lấp khoảng trống chữ T. |
| `7` | **Z** | Đỏ (`red`) | 4 hướng xoay, đối xứng với khối S. |

### 5.3. Điều khiển và Settings

| Mặc định | Chức năng |
|---|---|
| `←` / `→` | Di chuyển trái / phải, giữ để lặp |
| `↓` | Soft Drop, chỉ cộng điểm khi rơi thật |
| `↑` | Xoay thuận chiều kim đồng hồ theo SRS |
| `Z` | Xoay ngược chiều kim đồng hồ theo SRS; đổi được trong Settings |
| `Space` | Hard Drop, khóa ngay |
| `C` | Hold, mỗi khối một lần |
| `P` | Pause / Resume; `Esc` và `F1` luôn dùng được |
| `F4` hoặc ô `FX` | Đổi màu tia sét |
| `F2` | Về menu chính, kết thúc ván hiện tại |

Ở sảnh chờ bấm bánh răng **SETTINGS** để đổi từng phím bằng chuột, bật/tắt MUSIC, SFX, SHAKE, chọn một trong hai bản nhạc, hoặc khôi phục phím mặc định. Các phím chức năng `Esc`, `Enter`, `F1`–`F4` dành cho menu nên không gán được. Với UniKey/EVKey bật, có thể gán các phím không phải chữ như mũi tên, Shift và F5–F12. Nhấn `Esc` trong Settings, kể cả khi đang chờ gán phím, để trở về menu chính.

Trong ván, `Esc`/phím Pause/`F1` mở menu Pause có icon tiếp tục, chơi lại, âm thanh, rung và về menu. `HIGHSCORES` trên menu chính có tab ALL/EASY/NORMAL/HARD. Trước khi chơi phải bấm ô tên ở sảnh chờ, nhập tên rồi SAVE. Game Over tự lưu điểm cho profile đã chọn và cho Retry. FX TEST vẫn hỗ trợ nút DROP/AUTO DROP và phím Hard Drop hiện được gán.

### 5.4. Cách tính điểm (`Game::UpdateScore()`)

| Hành động | Điểm thưởng |
|---|---|
| Xóa **1 hàng** | `+100` điểm |
| Xóa **2 hàng** cùng lúc | `+300` điểm |
| Xóa **3 hàng** cùng lúc | `+500` điểm |
| Xóa **4 hàng** cùng lúc (**Tetris**) | `+800` điểm |
| **T-Spin** không xóa hàng | `+400` điểm |
| **T-Spin** xóa 1/2/3 hàng | `+800` / `+1200` / `+1600` điểm |
| **Back-to-Back** | Thêm 50% điểm gốc khi Tetris hoặc T-Spin xóa hàng tiếp sau một lần xóa khó; lượt không xóa hàng không ngắt chuỗi |
| **Combo** | Từ lượt xóa hàng thứ hai liên tiếp, thêm `50 × (số lượt liên tiếp − 1)` điểm |
| Nhấn xuống nhanh (**Soft Drop**) | `+1` điểm / mỗi hàng khối thật sự rơi |
| Thả khối ngay (**Hard Drop**) | `+2` điểm / mỗi hàng khối rơi |

Mốc điểm T-Spin và Back-to-Back tham khảo [bảng điểm Tetris Mind Bender](https://play.tetris.com/games/mindbender/). Combo `50 × (chuỗi − 1)` là quy tắc riêng của game này; mọi điểm xóa hàng giữ cùng thang điểm hiện có, không nhân Level.

### 5.5. Một số mẹo chơi cơ bản
- **Quan sát khung `Next`:** Dự tính trước vị trí đặt khối đang rơi dựa vào khối tiếp theo sắp xuất hiện.
- **Giữ bề mặt tương đối phẳng:** Tránh tạo các lỗ hổng bị che kín bên dưới vì rất khó lấp lại ở các lượt sau.
- **Chừa sẵn cột dọc cho khối `I`:** Chừa 1 cột trống ở mép trái hoặc phải để chờ khối `I` rơi xuống ăn nhiều hàng liên tiếp.

---

## 6. Tài liệu kỹ thuật liên quan & Giấy phép

- **[doc/Feature.md](doc/Feature.md):** Đặc tả chi tiết tính năng Core & Extended, đối chiếu trạng thái với mã nguồn hiện tại và lộ trình cải tiến.
- **[doc/Steps_to_development_Tetris.md](doc/Steps_to_development_Tetris.md):** Sơ đồ lớp OOP (Mermaid) và phân tích kỹ thuật từng bước từ 1 đến 12.
- **Giấy phép:** Dự án được phát hành theo giấy phép **MIT** — xem chi tiết tại [LICENSE](LICENSE).


### Tính năng trên nhánh `codex/player-settings-srs-audio`

Nhánh `codex/ccw-advanced-scoring` dựa trên `main` sau khi [PR #13](https://github.com/giabinh240207/Game_Tetris/pull/13) đã merge. Menu bánh răng mở Settings. Bấm ô phím rồi nhấn phím mới; `Esc` về menu chính, phím trùng hoặc phím dành cho menu bị từ chối. `RESET KEYS` trả về mũi tên, `Z`, `Space`, `C`, `P`. Với UniKey/EVKey đang bật, nên gán các phím mũi tên, Shift hoặc F5–F12 để tránh phím chữ bị bộ gõ xử lý. Pause cũng mở bằng `Esc`/`F1` cố định.

Ở sảnh chờ, bấm ô tên để thấy con trỏ và nhập tên ASCII (chữ, số, `_`, `-`); `EX: BINH` chỉ là gợi ý. Bấm `SAVE`/`Enter` để lưu trước khi START. Mỗi tên, không phân biệt chữ hoa/thường, là một profile với điểm cao riêng. Game Over tự lưu vào profile đang chọn. Bảng điểm giữ tối đa 10 bản ghi cho mỗi profile và độ khó; tab `ALL` hiển thị 10 điểm cao nhất toàn bộ. `data/player.txt`, điểm số và cài đặt đều ở máy cục bộ, không commit.

Nhạc mới: [Crazy / MatiasVME](https://opengameart.org/content/chiptune-loop-crazy) và [Overworld Theme / Louswan](https://opengameart.org/content/overworld-theme-0), đều công bố CC0 trên trang nguồn; file `.ogg` được đưa vào `Sounds/`. Tiếng click `.wav` tự tổng hợp trong dự án. Hai tệp âm thanh cũ `rotate.mp3` và `clear.mp3` vẫn dùng cho gameplay; nguồn cấp phép của chúng chưa được xác minh ở đây.

Tiếng pop menu, sét Hard Drop và tiếng khối đáp là các asset CC0; xem tên file gốc, tác giả và link tại [Sounds/ASSET_SOURCES.md](Sounds/ASSET_SOURCES.md). Tiếng sét được cắt còn 0,55 giây để khớp hiệu ứng hình và tránh chồng âm khi thả nhiều khối.

Gameplay dùng bảng SRS xoay hai chiều và lock delay 0,5 giây, tối đa 15 lần reset khi khối đã chạm mặt đất. Điểm T-Spin, Combo và Back-to-Back hiện trong ván; điểm rơi giữ nguyên. Chớp sáng và rung lúc đáp đất lấy màu của khối vừa rơi, gồm cả Hard Drop và khóa tự nhiên. Cần playtest cảm giác và tần suất T-Spin ở cả ba độ khó trước khi merge.
