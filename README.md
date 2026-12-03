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
- **Lưới chơi `20 × 10` (`30 × 30` px/ô)** với giao diện đồ họa `500 × 620` px chạy mượt ở `60 FPS`, sử dụng font pixel `Font/monogram.ttf`.
- **7 loại khối Tetromino chuẩn** (`I`, `J`, `L`, `O`, `S`, `Z`, `T`) với bảng màu riêng biệt và **cơ chế sinh khối ngẫu nhiên 7-Bag** (đảm bảo đủ 7 khối mới lặp vòng).
- **Xoay khối & kiểm tra va chạm** theo biên lưới và các ô đã khóa (tự động hoàn tác nếu xoay bị vướng).
- **Xem trước khối tiếp theo (`Next`)** được căn giữa tự động trong khung riêng.
- **Xóa hàng đầy & dồn hàng trên xuống** trong một lần quét, kèm **tính điểm liên tục** (xóa 1/2/3 hàng và Soft Drop).
- **Âm thanh đầy đủ** gồm nhạc nền lặp (`Sounds/music.mp3`) và hiệu ứng xoay khối (`Sounds/rotate.mp3`), xóa hàng (`Sounds/clear.mp3`).
- **Màn hình Game Over & Chơi lại nhanh** bằng phím `Enter`.

### Định hướng mở rộng tiếp theo
- Hoàn thiện tính điểm 4 hàng (Tetris), sửa reset điểm khi chơi lại, thêm **Hard Drop (`Space`)**, **Ghost Piece**, **Hold (`C`)**, **Menu & Pause (`P`)**, **3 mức độ khó**, **High Score / Bảng xếp hạng**, **Chơi với AI (2 màn hình)**, **Đổi khối kiểu Block Blast / Particle** và **Multiplayer**.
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
| Tài nguyên | Font TTF (`Font/monogram.ttf`), âm thanh MP3 (`Sounds/*.mp3`) |

### Thiết kế hướng đối tượng (OOP)

| Lớp / Module | File | Trách nhiệm chính |
|---|---|---|
| `Position` | `src/position.h`, `src/position.cpp` | Đóng gói tọa độ lưới `(row, col)` cho từng ô vuông nhỏ của khối. |
| `Block` | `src/Block.h`, `src/Block.cpp` | Lớp cơ sở trừu tượng hóa khối: lưu `id`, ma trận trạng thái xoay `map<int, vector<Position>>`, `rotationState`, vị trí dịch chuyển `(rowOffset, colOffset)` và các phương thức `Draw()`, `Move()`, `Rotate()`, `UndoRotation()`, `GetCellPosition()`. |
| `LBlock`..`ZBlock` | `src/Blocks.cpp` | 7 lớp con **kế thừa** từ `Block`, định nghĩa tọa độ 4 trạng thái xoay (`OBlock` 1 trạng thái) và vị trí spawn riêng cho từng khối. |
| `Grid` | `src/Grid.h`, `src/Grid.cpp` | Quản lý bảng chơi `20 × 10`: khởi tạo lưới, vẽ ô, kiểm tra biên (`IsCellOutside`), kiểm tra ô trống (`IsCellEmpty`), xóa hàng đầy và dồn hàng (`ClearFullRows`). |
| `Game` | `src/Game.h`, `src/Game.cpp` | Bộ điều phối trung tâm (**Composition** sở hữu `Grid` và `Block`): sinh khối 7-Bag, xử lý bàn phím, kiểm tra va chạm, khóa khối, tính điểm, reset ván chơi và quản lý vòng đời âm thanh (**RAII**). |
| `colors` | `src/colors.h`, `src/colors.cpp` | Bảng màu RGBA chuẩn hóa và hàm `GetCellColors()` ánh xạ theo chỉ số `0..7`. |

### Kỹ thuật lập trình nổi bật trong mã nguồn
- **Game Loop tách nhịp rơi (`60 FPS` + `EventTriggered`):** Cửa sổ vẽ và nhận phím liên tục ở `60 FPS`, còn tốc độ rơi tự động tách riêng bằng bộ đếm `GetTime()` (`0.1s/bước`), không làm giật khung hình.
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
│   ├── music.mp3                # Nhạc nền trong game
│   └── rotate.mp3               # Hiệu ứng âm thanh khi xoay khối
├── doc/
│   ├── Feature.md               # Đặc tả tính năng Core/Extended & đối chiếu code
│   └── Steps_to_development_Tetris.md  # Tài liệu kỹ thuật 12 bước & sơ đồ lớp OOP
├── src/
│   ├── main.cpp                 # Điểm vào chương trình, Game Loop & vẽ UI khung phụ
│   ├── Game.h / Game.cpp        # Lớp điều phối chính (logic, input, điểm, âm thanh)
│   ├── Grid.h / Grid.cpp        # Lớp lưới chơi 20x10 & xử lý xóa hàng
│   ├── Block.h / Block.cpp      # Lớp cơ sở cho khối Tetromino
│   ├── Blocks.cpp               # 7 lớp khối kế thừa (L, J, I, O, S, T, Z)
│   ├── position.h / position.cpp# Lớp tọa độ ô (row, col)
│   ├── colors.h / colors.cpp    # Định nghĩa bảng màu RGBA
│   └── Tetris.exe               # File thực thi Windows build cũ (lịch sử repo)
├── .gitignore                   # Bỏ qua build/, *.o, *.d, *.dSYM/, *.pdf, .DS_Store
├── LICENSE                      # Giấy phép MIT
├── Makefile                     # Cấu hình biên dịch C++17 + Raylib bằng Make
└── README.md                    # Tài liệu tổng quan, hướng dẫn build & chơi game
```

---

## 4. Hướng dẫn cài đặt & Build trên máy khác
*(Đang cập nhật...)*

## 5. Hướng dẫn chơi game
*(Đang cập nhật...)*

## 6. Tài liệu kỹ thuật liên quan & Giấy phép
*(Đang cập nhật...)*
