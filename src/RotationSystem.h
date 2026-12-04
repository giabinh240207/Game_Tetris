#pragma once
#include "Block.h"
#include "Grid.h"

// Super Rotation System (SRS): xoay khối kèm 5 vị trí thử (wall kick).
// Người chơi (Game::RotateBlock) và AI (TetrisAI) dùng CHUNG lớp này nên
// vị trí AI tính trước luôn trùng với vị trí khối thật sau khi xoay.
class RotationSystem {
public:
    // Thử xoay `block` trên `grid`. Thành công: khối đã ở trạng thái mới
    // (có thể đã bị kick lệch) và trả về true. Thất bại: khối giữ nguyên.
    static bool TryRotate(Block& block, const Grid& grid, bool clockwise);
};
