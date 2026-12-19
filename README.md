# 🎮 Game Tetris (OOP C++ & Raylib)

> Trò chơi xếp gạch **Tetris** viết lại theo hướng **Lập trình hướng đối tượng (OOP)** bằng **C++17** và thư viện đồ họa/âm thanh **Raylib**, giao diện pixel retro. Đồ án môn học **SS004** (UIT).

Game có ba chế độ: **chơi đơn**, **đấu với máy** (AI dùng thuật toán Heuristic Search) và **hai người chơi** trên cùng một bàn phím.

| Menu chính (`520 × 600`) | Chơi đơn (`600 × 680`) | Đấu với máy AI (`920 × 680`) |
|:---:|:---:|:---:|
| ![Menu chính](doc/images/new_main_menu.png) | ![Chơi đơn](doc/images/new_main_solo.png) | ![Đấu với máy AI](doc/images/new_main_versus_ai.png) |

---

## 📑 Mục lục

- [🎮 Game Tetris (OOP C++ \& Raylib)](#-game-tetris-oop-c--raylib)
  - [📑 Mục lục](#-mục-lục)
  - [1. Giới thiệu \& Tính năng](#1-giới-thiệu--tính-năng)
    - [Chế độ chơi](#chế-độ-chơi)
    - [Tính năng gameplay](#tính-năng-gameplay)
    - [Tính năng giao diện \& hệ thống](#tính-năng-giao-diện--hệ-thống)
  - [2. Cài đặt \& Chạy game](#2-cài-đặt--chạy-game)
    - [Yêu cầu](#yêu-cầu)
    - [2.1. macOS (Intel \& Apple Silicon)](#21-macos-intel--apple-silicon)
    - [2.2. Windows (MSYS2 / MinGW-w64)](#22-windows-msys2--mingw-w64)
    - [2.3. Linux (Ubuntu / Debian)](#23-linux-ubuntu--debian)
  - [3. Hướng dẫn chơi](#3-hướng-dẫn-chơi)
    - [3.1. Menu chính](#31-menu-chính)
    - [3.2. Chơi đơn (SINGLE PLAYER)](#32-chơi-đơn-single-player)
    - [3.3. Đấu với máy (PLAY VS AI)](#33-đấu-với-máy-play-vs-ai)
    - [3.4. Hai người chơi (TWO PLAYERS)](#34-hai-người-chơi-two-players)
    - [3.5. Luật đấu hai bàn \& hàng rác](#35-luật-đấu-hai-bàn--hàng-rác)
    - [3.6. Cách tính điểm](#36-cách-tính-điểm)
    - [3.7. Mẹo chơi](#37-mẹo-chơi)
  - [4. Kiến trúc OOP](#4-kiến-trúc-oop)
    - [4.1. Sơ đồ lớp](#41-sơ-đồ-lớp)
    - [4.2. Vai trò từng lớp](#42-vai-trò-từng-lớp)
    - [4.3. Nguyên lý OOP được áp dụng](#43-nguyên-lý-oop-được-áp-dụng)
  - [5. Thuật toán AI (Heuristic Search)](#5-thuật-toán-ai-heuristic-search)
  - [6. Kỹ thuật nổi bật trong mã nguồn](#6-kỹ-thuật-nổi-bật-trong-mã-nguồn)
  - [7. Cấu trúc thư mục](#7-cấu-trúc-thư-mục)
  - [8. Dữ liệu lưu trên máy](#8-dữ-liệu-lưu-trên-máy)
  - [9. Xử lý sự cố thường gặp](#9-xử-lý-sự-cố-thường-gặp)

---

## 1. Giới thiệu & Tính năng

**Tetris** là trò chơi giải đố kinh điển: người chơi điều khiển 7 loại khối **Tetromino** rơi từ trên xuống, di chuyển và xoay để lấp đầy các hàng ngang trên lưới `20 × 10`. Hàng đầy sẽ biến mất và cộng điểm; ván kết thúc khi khối mới không còn chỗ xuất hiện.

### Chế độ chơi

| Chế độ | Mô tả |
|---|---|
| **SINGLE PLAYER** | Chơi một mình, chọn Easy / Medium / Hard; điểm được lưu vào bảng xếp hạng theo tên người chơi. |
| **PLAY VS AI** | Hai bàn cạnh nhau: bạn bên trái, máy bên phải. Máy dùng **Heuristic Search** với 3 mức độ khó. Xóa nhiều hàng để gửi **hàng rác** sang bàn đối thủ. |
| **TWO PLAYERS** | Hai người chơi chung một bàn phím, mỗi người một bàn và một bộ phím riêng, có trao đổi hàng rác. Tốc độ tăng theo level cao nhất của hai người. |

### Tính năng gameplay
- **7 khối Tetromino** (`I`, `J`, `L`, `O`, `S`, `T`, `Z`) sinh theo cơ chế **7-Bag**: mỗi vòng 7 khối đều xuất hiện đủ, không bị lặp một loại quá lâu.
- **Xoay SRS hai chiều** (thuận và ngược chiều kim đồng hồ) với bảng **wall kick** 5 vị trí thử, riêng cho khối `I` và nhóm `J/L/S/T/Z`.
- **Ghost Piece** báo trước vị trí khối sẽ đáp; **Hold** cất khối để dùng sau (một lần mỗi khối); khung **Next** xem trước khối kế tiếp.
- **Lock delay 0,5 giây** khi khối chạm đáy (tối đa 15 lần gia hạn), giữ phím để di chuyển/rơi liên tục (DAS/ARR).
- **Tính điểm nâng cao:** xóa 1–4 hàng, **T-Spin**, **Combo**, **Back-to-Back**, cộng điểm Soft Drop / Hard Drop.
- **Level & tốc độ:** mỗi 5 hàng xóa lên 1 level, khối rơi nhanh hơn ~12% mỗi level.
- **Bảng xếp hạng:** lưu điểm cao theo tên người chơi, xem từ menu chính.
- **Đếm ngược vào ván (Countdown):** đếm ngược `3 → 2 → 1 → GO!` trước khi khối bắt đầu rơi để người chơi sẵn sàng.
- **Hiệu ứng:** tia sét khi Hard Drop (đổi màu bằng `F4`), chớp sáng hàng vừa xóa, điểm thưởng hiện giữa bảng, rung hình khi khối đáp (bật/tắt được).
- **Countdown:** đếm ngược `3 → 2 → 1 → GO!` trước khi bắt đầu hoặc chơi lại ván đấu. Tạm khóa gameplay input và gravity trong quá trình đếm ngược.
- **Danger Zone:** cảnh báo trực quan khi các locked blocks tiến vào 4 hàng trên cùng của bàn chơi. Hiển thị vùng cảnh báo màu đỏ và tự động biến mất khi các khối gạch rời khỏi vùng nguy hiểm.


### Tính năng giao diện & hệ thống
- Giao diện **pixel retro** dùng sprite trong `Assets/sprites/` và font **Press Start 2P**; điều khiển được bằng cả chuột và bàn phím.
- **Hồ sơ người chơi:** đặt tên ở menu chính; mỗi tên có bảng điểm cao riêng.
- **TOP SCORES:** Top 10 toàn bộ hoặc lọc theo độ khó (`ALL / EASY / MED / HARD`).
- **SETTINGS:** bật/tắt và chỉnh âm lượng nhạc, SFX; chọn 1 trong 2 bản nhạc chiptune; bật/tắt rung hình; **đổi phím** cho 8 thao tác.
- **GUIDE:** bảng tóm tắt phím điều khiển và cách tính điểm.
- Âm thanh: nhạc nền CC0, tiếng xoay, xóa hàng, Hard Drop, khối đáp, click menu.

---

## 2. Cài đặt & Chạy game

### Yêu cầu
- Trình biên dịch **C++17**: `clang++` (macOS) hoặc `g++` (Windows MinGW-w64 / Linux).
- Thư viện **Raylib** (khuyên dùng `5.0` trở lên, đã kiểm thử với `6.2`).
- **Git** để tải mã nguồn.

```bash
git clone https://github.com/giabinh240207/Game_Tetris.git
cd Game_Tetris
```

> ⚠️ **Luôn chạy game từ thư mục gốc `Game_Tetris/`.** Game nạp `Assets/`, `Font/`, `Sounds/`, `Effects/` bằng đường dẫn tương đối; chạy từ chỗ khác sẽ mất hình và âm thanh.

### 2.1. macOS (Intel & Apple Silicon)

1. Cài công cụ biên dịch: `xcode-select --install`
2. Cài Raylib:
   - Cách nhanh: `brew install raylib`
   - macOS cũ (ví dụ Monterey) không có bản Homebrew dựng sẵn: build Raylib từ mã nguồn (~15 giây):
     ```bash
     git clone --depth 1 --branch 6.2 https://github.com/raysan5/raylib.git /tmp/raylib-build
     make -C /tmp/raylib-build/src PLATFORM=PLATFORM_DESKTOP RAYLIB_LIBTYPE=STATIC -j4
     mkdir -p /usr/local/include /usr/local/lib
     cp /tmp/raylib-build/src/{raylib.h,raymath.h,rlgl.h} /usr/local/include/
     cp /tmp/raylib-build/src/libraylib.a /usr/local/lib/
     rm -rf /tmp/raylib-build
     ```
3. Biên dịch và chạy bằng [Makefile](Makefile) (tự nhận Raylib ở `/opt/homebrew` hoặc `/usr/local`, tự gom mọi file trong `src/`):
   ```bash
   make run        # Build bản debug rồi mở game
   make release    # Build tối ưu -O2 -> build/tetris (chạy mượt hơn, nên dùng khi chơi thật)
   make debug      # Chỉ build bản debug (-g -O0)
   make clean      # Xóa thư mục build/
   ```
4. Trong **VS Code**: cài extension **C/C++** (`ms-vscode.cpptools`), nhấn `Cmd + Shift + B` để build, `F5` để chạy/debug bằng LLDB.

### 2.2. Windows (MSYS2 / MinGW-w64)

1. Cài **MSYS2**, mở terminal **MSYS2 UCRT64** rồi cài `gcc` và `raylib`:
   ```bash
   pacman -Syu
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-raylib
   ```
2. Build:
   - **PowerShell:** chạy `./scripts/build-windows.ps1`. Script tự đóng bản game cũ, build ra `build/tetris.exe` và chép DLL cần thiết.
   - **Hoặc thủ công** trong terminal MSYS2 UCRT64:
     ```bash
     mkdir -p build
     g++ -std=c++17 src/*.cpp -Isrc -o build/tetris.exe -lraylib -lopengl32 -lgdi32 -lwinmm
     ./build/tetris.exe
     ```
3. **Đóng gói cho máy khác:** chạy `./scripts/package-windows.ps1` để tạo `build/Tetris-Windows-Portable.zip` (gồm EXE, DLL, hình, font, âm thanh). Giải nén **toàn bộ** ZIP rồi mở `Start-Game.bat` hoặc `tetris.exe`; không chạy riêng file EXE.

### 2.3. Linux (Ubuntu / Debian)

1. Cài công cụ và thư viện phụ thuộc:
   ```bash
   sudo apt update
   sudo apt install -y build-essential git libasound2-dev libx11-dev libxrandr-dev libxi-dev \
       libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev
   ```
   - Có gói sẵn: `sudo apt install -y libraylib-dev`
   - Không có gói: build từ nguồn:
     ```bash
     git clone --depth 1 --branch 6.2 https://github.com/raysan5/raylib.git /tmp/raylib-build
     make -C /tmp/raylib-build/src PLATFORM=PLATFORM_DESKTOP -j$(nproc)
     sudo make -C /tmp/raylib-build/src install && sudo ldconfig
     rm -rf /tmp/raylib-build
     ```
2. Build và chạy từ thư mục gốc:
   ```bash
   mkdir -p build
   g++ -std=c++17 src/*.cpp -Isrc -o build/tetris -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
   ./build/tetris
   ```

---

## 3. Hướng dẫn chơi

### 3.1. Menu chính

| Mục | Chức năng |
|---|---|
| Ô **P1: TÊN** | Bấm vào để nhập tên (chữ, số, `_`, `-`, tối đa 12 ký tự); `Enter` hoặc bấm ra ngoài để lưu. Mỗi tên có bảng điểm riêng. |
| **TOP SCORES** | Bảng xếp hạng Top 10; `←` / `→` hoặc bấm tab để lọc theo độ khó. |
| **SINGLE PLAYER** | Chọn độ khó rồi vào ván chơi đơn. |
| **TWO PLAYERS** | Mở bảng hướng dẫn phím của P1 và P2, bấm **START** để vào trận. |
| **PLAY VS AI** | Chọn độ khó của máy rồi vào trận. |
| **SETTINGS** / **GUIDE** | Cài đặt âm thanh, phím / Xem hướng dẫn nhanh. |

Di chuyển giữa các nút bằng phím mũi tên (hoặc `W` `A` `S` `D`), chọn bằng `Enter` hoặc chuột. `Esc` ở menu chính để thoát game; ở các màn khác `Esc` để quay lại.

### 3.2. Chơi đơn (SINGLE PLAYER)

**Phím mặc định** (đổi được trong **SETTINGS → CONTROLS**):

| Phím | Chức năng |
|---|---|
| `←` / `→` (hoặc `A` / `D`) | Di chuyển trái / phải, giữ để di chuyển liên tục |
| `↓` (hoặc `S`) | Soft Drop: rơi nhanh, `+1` điểm mỗi hàng |
| `↑` (hoặc `W`) | Xoay thuận chiều kim đồng hồ |
| `Z` | Xoay ngược chiều kim đồng hồ |
| `Space` | Hard Drop: rơi tức thì và khóa ngay, `+2` điểm mỗi hàng |
| `C` | Hold: cất / đổi khối (một lần mỗi khối) |
| `P`, `Esc`, `F1` | Tạm dừng (Resume / Retry / Settings / Main Menu) |
| `F2` | Về menu chính |
| `F4` | Đổi màu tia sét Hard Drop (theo màu khối / trắng / xám) |

Phím `W` `A` `S` `D` chỉ là phím phụ khi chúng chưa được gán cho thao tác khác. Các phím `Esc`, `Enter`, `F1`–`F4` dành cho menu nên không gán được. Nếu đang bật bộ gõ tiếng Việt (UniKey/EVKey), nên gán phím mũi tên, Shift hoặc `F5`–`F12` để tránh phím chữ bị bộ gõ chặn.

**Độ khó & tốc độ rơi:**

| Độ khó | Tốc độ ban đầu | Mỗi level | Nhanh nhất |
|---|---|---|---|
| Easy | `0.45` giây/ô | × `0.88` | `0.05` giây/ô |
| Medium | `0.25` giây/ô | × `0.88` | `0.05` giây/ô |
| Hard | `0.10` giây/ô | × `0.88` | `0.05` giây/ô |

Level = `1 + số hàng đã xóa / 5`. Khi Game Over, điểm được lưu tự động cho tên đang chọn; nếu phá kỷ lục sẽ hiện **NEW HIGH SCORE!**

### 3.3. Đấu với máy (PLAY VS AI)

- Bàn **trái là bạn** (dùng phím trong Settings như chơi đơn, có Hold), bàn **phải là máy**.
- Độ khó chọn ở đầu trận quyết định cả **sức mạnh của máy** lẫn **tốc độ rơi** của hai bàn:

| Mức | Cách máy chọn nước đi | Thời gian suy nghĩ | Mỗi thao tác | Cách thả |
|---|---|---|---|---|
| **Easy** | Chỉ xét khối hiện tại, cộng nhiễu ngẫu nhiên nên hay đặt sai | 0,45 giây | 0,16 giây | Soft Drop |
| **Medium** | Chọn vị trí tốt nhất cho khối hiện tại | 0,25 giây | 0,09 giây | Hard Drop |
| **Hard** | Nhìn trước cả khối **Next** (2 khối) | 0,10 giây | 0,045 giây | Hard Drop |

- Khung **THINKING** nhấp nháy khi máy đang tính nước đi.

### 3.4. Hai người chơi (TWO PLAYERS)

| | Di chuyển | Xoay | Rơi tức thì |
|---|---|---|---|
| **P1** (bàn trái) | `←` `→` `↓` | `↑` | `Command` (macOS) / `Ctrl` (Windows, Linux), bên trái hoặc phải |
| **P2** (bàn phải) | `A` `D` `S` | `W` | `Space` |

- Không cần chọn độ khó: trận luôn bắt đầu ở tốc độ **Medium**.
- Hai bàn dùng **chung một tốc độ**, tính theo **level cao nhất của hai người**: ai lên level thì cả hai cùng rơi nhanh hơn.
- Chế độ 2 người không có Hold và xoay ngược. `Esc` hoặc `F1` để tạm dừng.

### 3.5. Luật đấu hai bàn & hàng rác

Áp dụng cho cả **PLAY VS AI** và **TWO PLAYERS**.

| Xóa cùng lúc | Gửi sang đối thủ |
|---|---|
| 1 hàng | 0 hàng rác |
| 2 hàng | 1 hàng rác |
| 3 hàng | 2 hàng rác |
| 4 hàng (Tetris) | 4 hàng rác |
| T-Spin | 2 hàng rác cho mỗi hàng xóa |

- Rác gửi tới nằm chờ ở ô **INCOMING** (đỏ). Nếu lượt khóa khối tiếp theo bạn **không xóa được hàng**, toàn bộ rác chèn vào đáy bàn (màu xám, chừa một ô trống ngẫu nhiên) và đẩy mọi thứ lên.
- Nếu bạn **xóa được hàng**, đòn tấn công trước hết **hủy** rác đang chờ của mình, phần dư mới gửi sang đối thủ.
- Ô **SENT** đếm tổng số hàng rác bạn đã gửi.
- Ai bị khối tràn khỏi đỉnh bàn trước là **thua**. Màn kết quả hiện người thắng, thời gian, điểm, số hàng, số rác đã gửi và nút **REMATCH**.
- Ván đấu hai bàn không ghi vào bảng xếp hạng.

### 3.6. Cách tính điểm

| Hành động | Điểm |
|---|---|
| Xóa 1 / 2 / 3 hàng | `+100` / `+300` / `+500` |
| Xóa 4 hàng (**Tetris**) | `+800` |
| **T-Spin** không xóa hàng | `+400` |
| **T-Spin** xóa 1 / 2 / 3 hàng | `+800` / `+1200` / `+1600` |
| **Back-to-Back** | Thêm 50% điểm gốc khi Tetris hoặc T-Spin xóa hàng liên tiếp nhau (lượt không xóa hàng không làm đứt chuỗi) |
| **Combo** | Từ lượt xóa hàng thứ hai liên tiếp: thêm `50 × (số lượt liên tiếp − 1)` |
| Soft Drop | `+1` mỗi hàng khối thật sự rơi |
| Hard Drop | `+2` mỗi hàng khối rơi |

**T-Spin** được tính khi khối `T` vừa xoay thành công là thao tác cuối cùng trước khi khóa và ít nhất 3 trong 4 góc quanh tâm khối bị chắn. Mốc điểm T-Spin và Back-to-Back tham khảo [bảng điểm Tetris Mind Bender](https://play.tetris.com/games/mindbender/); Combo là quy tắc riêng của game này.

### 3.7. Mẹo chơi
- **Nhìn khung Next** để tính trước chỗ đặt khối hiện tại.
- **Giữ mặt bàn phẳng**, tránh tạo lỗ bị che kín bên dưới.
- **Chừa một cột** ở mép cho khối `I` để ăn 4 hàng (Tetris) — vừa nhiều điểm vừa gửi được nhiều rác nhất.
- Khi đấu, thấy **INCOMING** tăng thì ưu tiên xóa hàng ngay để hủy rác.

---

## 4. Kiến trúc OOP

### 4.1. Sơ đồ lớp

```mermaid
classDiagram
    class Block {
        +int id
        +Move(row, col)
        +Rotate()
        +UndoRotation()
        +GetCellPosition()
        #GenerateRotations(boxSize)
    }
    class LBlock
    class IBlock
    class TBlock
    Block <|-- LBlock
    Block <|-- IBlock
    Block <|-- TBlock

    class Grid {
        +CanPlace(block) bool
        +ClearFullRows() int
        +AddGarbageRows(count, holeCol) bool
    }
    class RotationSystem {
        +TryRotate(block, grid, clockwise)$ bool
    }
    class ControlScheme {
        +IsDown(action) bool
        +IsPressed(action) bool
    }
    class Game {
        +HandleInput()
        +MoveBlockLeft()
        +MoveBlockRight()
        +MoveBlockDown() bool
        +RotateBlock(clockwise)
        +HardDrop()
        +HoldBlock() bool
        +ReceiveGarbage(lines)
        +TakeOutgoingGarbage() int
    }
    Game *-- Grid
    Game *-- Block
    Game ..> RotationSystem
    Game o-- ControlScheme

    class TetrisAI {
        +FindBestMove(grid, current, next, difficulty) AIMove
    }
    class AIPlayer {
        +Update(game, dt)
    }
    AIPlayer *-- TetrisAI
    TetrisAI ..> RotationSystem

    class VersusMatch {
        <<abstract>>
        +Start(difficulty)
        +Update()
        +TogglePause()
        #ConfigureBoards()*
        #UpdateRightBoard(dt)*
    }
    class AIMatch
    class TwoPlayerMatch
    VersusMatch <|-- AIMatch
    VersusMatch <|-- TwoPlayerMatch
    VersusMatch o-- Game : left board
    VersusMatch *-- Game : right board
    AIMatch *-- AIPlayer
    TwoPlayerMatch *-- ControlScheme

    class UIManager
    class AssetManager
    class ScoreStore
    UIManager o-- Game
    UIManager *-- AIMatch
    UIManager *-- TwoPlayerMatch
    UIManager o-- AssetManager
    UIManager o-- ScoreStore
```

*(Sơ đồ rút gọn: chỉ vẽ 3 trong 7 lớp khối và các phương thức chính.)*

### 4.2. Vai trò từng lớp

| Lớp | File | Trách nhiệm |
|---|---|---|
| `Position` | `src/position.*` | Tọa độ ô `(row, col)`. |
| `Block` | `src/Block.*` | Lớp cơ sở của khối: `id`, sinh 4 trạng thái xoay bằng phép xoay ma trận `GenerateRotations()`, di chuyển, xoay, vẽ. |
| `LBlock` … `ZBlock` | `src/Blocks.*` | 7 lớp con **kế thừa** `Block`, chỉ khai báo trạng thái gốc `cells[0]` rồi gọi `GenerateRotations()` và vị trí xuất hiện. |
| `Grid` | `src/Grid.*` | Lưới `20 × 10`: quy tắc va chạm duy nhất `CanPlace()`, xóa và dồn hàng, chèn hàng rác. |
| `RotationSystem` | `src/RotationSystem.*` | Bảng xoay **SRS** + wall kick, dùng **chung** cho người chơi và AI. |
| `Game` | `src/Game.*` | Luật chơi của **một bàn**: 7-Bag, nhận phím, trọng lực, lock delay, Hold, tính điểm, hàng rác, hiệu ứng, âm thanh (RAII). `Game(false)` tạo bàn không mở âm thanh để hai bàn chạy cùng lúc. |
| `ControlScheme` | `src/ControlScheme.*` | Bộ phím riêng cho từng bàn (một thao tác có thể gán nhiều phím). |
| `Settings` | `src/Settings.*` | Phím và tùy chọn âm thanh/rung, lưu `data/settings.txt`. |
| `TetrisAI` | `src/TetrisAI.*` | "Bộ não" của máy: Heuristic Search tìm vị trí đặt khối tốt nhất. |
| `AIPlayer` | `src/AIPlayer.*` | "Đôi tay" của máy: thực hiện nước đi bằng đúng các thao tác người chơi có, theo nhịp từng độ khó. |
| `VersusMatch` | `src/VersusMatch.*` | **Lớp cơ sở trừu tượng** cho trận hai bàn: trọng lực, trao đổi hàng rác, tạm dừng, thắng/thua. |
| `AIMatch` | `src/AIMatch.*` | Kế thừa `VersusMatch`: bàn phải do `AIPlayer` điều khiển. |
| `TwoPlayerMatch` | `src/TwoPlayerMatch.*` | Kế thừa `VersusMatch`: bàn phải do P2 điều khiển; hai bàn dùng chung level tốc độ. |
| `ScoreStore` | `src/ScoreStore.*` | Đọc/ghi bảng điểm cao, lọc Top 10 theo độ khó. |
| `PlayerProfile` | `src/PlayerProfile.*` | Chuẩn hóa và lưu tên người chơi. |
| `AssetManager` | `src/AssetManager.*` | Nạp và vẽ sprite, font, ô khối, khung (RAII). |
| `UIManager` | `src/UIManager.*` | Máy trạng thái các màn hình (menu, chơi, tạm dừng, cài đặt, đấu…), xử lý chuột/phím và vẽ giao diện. |
| `UIConstants.h`, `colors.*` | | Kích thước, tốc độ, bảng màu dùng chung. |

### 4.3. Nguyên lý OOP được áp dụng

- **Đóng gói (Encapsulation):** dữ liệu nội bộ như trạng thái xoay, bộ đếm lock delay, hàng rác đang chờ đều `private`; lớp khác chỉ dùng qua phương thức công khai (ví dụ `AIPlayer` điều khiển `Game` chỉ bằng `RotateBlock()`, `MoveBlockLeft()`, `HardDrop()`…).
- **Kế thừa (Inheritance):** 7 khối kế thừa `Block`; `AIMatch` và `TwoPlayerMatch` kế thừa `VersusMatch`.
- **Đa hình (Polymorphism):** `VersusMatch` gọi các hàm ảo `ConfigureBoards()`, `UpdateRightBoard()`, `SpeedLevelOf()`; mỗi lớp con tự quyết định ai điều khiển bàn phải và tốc độ tính thế nào. `UIManager` dùng chung một màn hình đấu cho cả hai chế độ.
- **Trừu tượng & tách trách nhiệm:** "não" (`TetrisAI`) tách khỏi "tay" (`AIPlayer`) và "trọng tài" (`VersusMatch`); luật va chạm và luật xoay mỗi thứ chỉ có một nơi (`Grid::CanPlace`, `RotationSystem`) nên người chơi và máy luôn theo cùng một luật.
- **Quản lý tài nguyên theo RAII:** `AssetManager` và `Game` nạp tài nguyên trong constructor, giải phóng trong destructor.

---

## 5. Thuật toán AI (Heuristic Search)

Mỗi khi có khối mới, `TetrisAI::FindBestMove()` làm các bước sau:

1. **Liệt kê nước đi:** thử mọi trạng thái xoay (qua `RotationSystem`, có wall kick) rồi dịch khối sang trái/phải tới hết chỗ, mỗi vị trí kiểm tra bằng `Grid::CanPlace()`.
2. **Mô phỏng:** với mỗi vị trí, sao chép lưới, thả khối xuống đáy, khóa và xóa hàng.
3. **Chấm điểm** lưới kết quả bằng hàm đánh giá:

   $$\text{Score} = -0.51 \cdot \text{AggregateHeight} + 0.76 \cdot \text{CompleteLines} - 0.36 \cdot \text{Holes} - 0.18 \cdot \text{Bumpiness}$$

   - *AggregateHeight:* tổng chiều cao các cột.
   - *CompleteLines:* số hàng xóa được.
   - *Holes:* số ô trống bị che bởi ô phía trên.
   - *Bumpiness:* tổng chênh lệch chiều cao giữa hai cột liền kề.
   - Vị trí làm khối tràn khỏi đỉnh bị phạt rất nặng.
4. **Theo độ khó:**
   - *Easy:* cộng nhiễu ngẫu nhiên `±1.2` vào điểm, nên đôi khi chọn sai.
   - *Medium:* chọn vị trí có điểm cao nhất (greedy).
   - *Hard:* với mỗi vị trí của khối hiện tại, thử tiếp mọi vị trí của **khối Next** và lấy điểm tốt nhất của cả hai bước (2-ply lookahead).
5. **Thực thi:** `TetrisAI` trả về **vị trí đích** (trạng thái xoay + cột), không phải chuỗi phím. `AIPlayer` xoay và dịch khối từng bước theo nhịp của độ khó, mỗi bước kiểm tra lại vị trí thật; nếu bị trọng lực hoặc wall kick làm lệch thì tự tính lại (tối đa 2 lần) rồi thả khối.

Trong kiểm thử tự động (500 khối mỗi ván), mức Hard không thua ván nào và xóa trung bình gần 200 hàng mỗi ván.

---

## 6. Kỹ thuật nổi bật trong mã nguồn

- **Vòng lặp game 60 FPS tách nhịp rơi:** vẽ và nhận phím mỗi khung hình; trọng lực chạy theo bộ đếm thời gian riêng của từng bàn.
- **7-Bag với `std::mt19937`:** rút ngẫu nhiên từng khối khỏi túi 7 khối, hết túi mới nạp lại.
- **Sinh trạng thái xoay bằng phép xoay ma trận (`Block::GenerateRotations`):** chỉ định nghĩa trạng thái gốc `cells[0]` rồi xoay 90° theo công thức $(r, c) \mapsto (c, N - 1 - r)$, giảm lặp code trong `src/Blocks.cpp` và đảm bảo chuẩn SRS.
- **Một quy tắc va chạm duy nhất (`Grid::CanPlace`):** cho phép khối nhô lên trên đỉnh lúc mới sinh, dùng chung cho người chơi, Ghost Piece, Hard Drop và AI.
- **Xóa và dồn hàng trong một lượt quét `O(R × C)`:** `Grid::ClearFullRows()` duyệt từ đáy lên, vừa xóa vừa dồn hàng.
- **Cắt vùng vẽ (`BeginScissorMode`)** để khối nhô trên đỉnh không vẽ đè ra ngoài khung bàn.
- **Cửa sổ đổi kích thước theo màn hình:** `520 × 600` cho menu và các màn phụ, `600 × 680` cho chơi đơn, `920 × 680` cho hai bàn.

---

## 7. Cấu trúc thư mục

```text
Game_Tetris/
├── Assets/sprites/          # Sprite giao diện pixel: nút, khung, icon, ô khối, tiêu đề
├── Effects/                 # Sprite tia sét Hard Drop
├── Font/                    # PressStart2P-Regular.ttf (chính), monogram.ttf (dự phòng)
├── Sounds/                  # Nhạc nền, SFX và ASSET_SOURCES.md (nguồn & giấy phép)
├── data/                    # Dữ liệu người chơi trên máy (tự tạo, không commit)
├── doc/
│   ├── images/                          # Ảnh chụp cửa sổ game thực tế (so sánh bản cũ & mới)
│   ├── Feature.md                       # Đặc tả tính năng & đối chiếu mã nguồn
│   └── Steps_to_development_Tetris.md   # Các bước phát triển, sơ đồ lớp OOP, so sánh bản cũ/mới & danh mục asset
├── scripts/
│   ├── build-windows.ps1                # Build trên Windows (MSYS2)
│   ├── package-windows.ps1              # Đóng gói bản chơi portable cho Windows
│   ├── slice_assets.py                  # Cắt sprite từ asset sheet
│   └── generate-tutorial-sounds.py      # Tạo các tiếng pixel tutorial_*.wav
├── src/
│   ├── main.cpp                         # Điểm vào: tạo cửa sổ, vòng lặp game
│   ├── UIManager.* / UIConstants.h      # Màn hình, menu, HUD, hằng số giao diện
│   ├── AssetManager.*                   # Nạp & vẽ sprite, font
│   ├── Game.*                           # Luật chơi của một bàn
│   ├── Grid.* / Block.* / Blocks.*      # Lưới, khối cơ sở, 7 khối con
│   ├── RotationSystem.*                 # Xoay SRS + wall kick
│   ├── ControlScheme.* / Settings.*     # Bộ phím, cài đặt
│   ├── TetrisAI.* / AIPlayer.*          # AI: tìm nước đi & thực thi
│   ├── VersusMatch.* / AIMatch.* / TwoPlayerMatch.*   # Trận đấu hai bàn
│   ├── ScoreStore.* / PlayerProfile.*   # Bảng điểm, tên người chơi
│   └── colors.* / position.*            # Bảng màu, tọa độ ô
├── .vscode/                 # Cấu hình build/debug cho VS Code
├── Makefile
├── LICENSE
└── README.md
```

---

## 8. Dữ liệu lưu trên máy

Thư mục `data/` được tạo tự động khi chơi và đã nằm trong `.gitignore`:

| File | Nội dung |
|---|---|
| `data/player.txt` | Tên người chơi đang chọn. |
| `data/highscores.txt` | Bảng điểm: mỗi dòng gồm điểm, số hàng, độ khó, thời điểm, tên. Giữ tối đa 10 ván cho mỗi người chơi ở mỗi độ khó. |
| `data/settings.txt` | Phím đã gán, bật/tắt nhạc/SFX/rung, bản nhạc, âm lượng. |

Xóa file tương ứng để đặt lại về mặc định.

---

## 9. Xử lý sự cố thường gặp

| Hiện tượng | Cách xử lý |
|---|---|
| Không có hình, chữ hoặc âm thanh | Chạy game từ thư mục gốc `Game_Tetris/` (ví dụ `./build/tetris`), không chạy từ bên trong `build/`. |
| `raylib.h: No such file or directory` | Chưa cài Raylib hoặc cài ở đường dẫn khác; xem mục [2](#2-cài-đặt--chạy-game). |
| Phím chữ không ăn khi đang bật UniKey/EVKey | Tắt bộ gõ tiếng Việt khi chơi, hoặc gán phím mũi tên / Shift / `F5`–`F12` trong Settings. |
| Chế độ 2 người: bấm nhiều phím cùng lúc bị mất phím | Giới hạn phần cứng của một số bàn phím laptop (không nhận đủ phím cùng lúc); thử bàn phím rời. |
| Hơi giật một chút mỗi khi máy (Hard) đặt khối | Bản debug chưa tối ưu; build bằng `make release` để chạy mượt. |
| Muốn đặt lại phím / điểm | Dùng **RESET KEYS** trong Settings, hoặc xóa file trong `data/`. |

---

