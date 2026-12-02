# Tài liệu kỹ thuật: Game Tetris

## 1. Tổng quan

Tài liệu này mô tả các tính năng của game Tetris, chia thành hai nhóm:

- **Tính năng chính (Core):** bắt buộc phải có để game chơi được. Ưu tiên phát triển trước.
- **Tính năng phụ (Extended):** phát triển thêm sau khi hoàn thành phần chính.

---

## 2. Tính năng chính (Core)

### 2.1. Giao diện game

Vẽ giao diện chơi gồm:

| Thành phần | Mô tả |
|---|---|
| Bảng chơi (board) | Lưới ô vuông, nơi các khối rơi và xếp chồng |
| Khung khối tiếp theo | Hiển thị khối sẽ xuất hiện kế tiếp |
| Bảng điểm | Hiển thị điểm số hiện tại |

### 2.2. Bảy loại khối (Tetromino)

Game có 7 khối khác nhau, rơi từ trên xuống dưới bảng chơi:

| Khối | Màu (theo hình minh họa) |
|---|---|
| I | Xanh lơ (cyan) |
| J | Xanh dương |
| L | Cam |
| S | Xanh lá |
| Z | Đỏ |
| T | Tím |
| O | Vàng |

### 2.3. Xoay khối

Người chơi có thể xoay khối đang rơi để xếp vào vị trí phù hợp.

### 2.4. Khối tiếp theo (Next piece)

Hiển thị trước khối sẽ rơi xuống kế tiếp để người chơi lên kế hoạch.

### 2.5. Xóa hàng

- Khi một hàng ngang được lấp đầy, hàng đó bị xóa.
- Các hàng phía trên rơi xuống thay thế.
- Mỗi lần xóa hàng sẽ được cộng điểm.

### 2.6. Tính điểm

Điểm số được cộng khi xóa hàng và hiển thị liên tục trên giao diện.

### 2.7. Điều khiển

| Phím | Chức năng |
|---|---|
| `→` | Di chuyển khối sang phải |
| `←` | Di chuyển khối sang trái |
| `↓` | Tăng tốc độ rơi của khối (soft drop) |
| `↑` | Xoay khối |
| `Space` | Thả khối xuống vị trí đáy ngay lập tức (hard drop) |

### 2.8. Game over

Game kết thúc khi có khối chạm đỉnh bảng chơi.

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
- Mục 3.8 và 3.9 cần được thống nhất rõ phạm vi trước khi triển khai.x`