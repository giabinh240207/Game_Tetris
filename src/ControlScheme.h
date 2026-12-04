#pragma once
#include <array>
#include <string>
#include <vector>
#include "Settings.h"

// Bộ phím điều khiển riêng cho một bàn chơi (dùng trong chế độ 2 người).
// Mỗi hành động có thể gán nhiều phím (ví dụ Command trái và Command phải);
// hành động không gán phím nào thì bị tắt (ví dụ Hold ở chế độ 2 người).
class ControlScheme {
public:
    ControlScheme& Bind(Action action, int key);

    bool IsDown(Action action) const;
    bool IsPressed(Action action) const;
    // Tên phím đầu tiên của hành động, "-" nếu chưa gán
    std::string KeyLabel(Action action) const;

    // Người chơi 1: mũi tên trái/phải/xuống di chuyển, mũi tên lên xoay,
    // Command (macOS) hoặc Control (Windows/Linux) để Hard Drop.
    static ControlScheme VersusPlayerOne();
    // Người chơi 2: A/D/S di chuyển, W xoay, Space để Hard Drop.
    static ControlScheme VersusPlayerTwo();

private:
    std::array<std::vector<int>, static_cast<int>(Action::Count)> keys;
};
