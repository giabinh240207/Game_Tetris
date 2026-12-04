#include "RotationSystem.h"

namespace {
constexpr int O_BLOCK_ID = 4;
constexpr int I_BLOCK_ID = 3;

// Độ dời {row, col} cho từng trạng thái xuất phát (0..3), 5 lần thử mỗi trạng thái
const Position kJlstzClockwise[4][5] = {
    {{0, 0}, {0, -1}, {-1, -1}, {2, 0}, {2, -1}},
    {{0, 0}, {0, 1}, {1, 1}, {-2, 0}, {-2, 1}},
    {{0, 0}, {0, 1}, {-1, 1}, {2, 0}, {2, 1}},
    {{0, 0}, {0, -1}, {1, -1}, {-2, 0}, {-2, -1}}
};
const Position kIClockwise[4][5] = {
    {{0, 0}, {0, -2}, {0, 1}, {1, -2}, {-2, 1}},
    {{0, 0}, {0, -1}, {0, 2}, {-2, -1}, {1, 2}},
    {{0, 0}, {0, 2}, {0, -1}, {-1, 2}, {2, -1}},
    {{0, 0}, {0, 1}, {0, -2}, {2, 1}, {-1, -2}}
};
const Position kJlstzCounter[4][5] = {
    {{0, 0}, {0, 1}, {-1, 1}, {2, 0}, {2, 1}},
    {{0, 0}, {0, 1}, {1, 1}, {-2, 0}, {-2, 1}},
    {{0, 0}, {0, -1}, {-1, -1}, {2, 0}, {2, -1}},
    {{0, 0}, {0, -1}, {1, -1}, {-2, 0}, {-2, -1}}
};
const Position kICounter[4][5] = {
    {{0, 0}, {0, -1}, {0, 2}, {-2, -1}, {1, 2}},
    {{0, 0}, {0, 2}, {0, -1}, {-1, 2}, {2, -1}},
    {{0, 0}, {0, 1}, {0, -2}, {2, 1}, {-1, -2}},
    {{0, 0}, {0, -2}, {0, 1}, {1, -2}, {-2, 1}}
};
}  // namespace

bool RotationSystem::TryRotate(Block& block, const Grid& grid, bool clockwise) {
    if (block.id == O_BLOCK_ID || block.cells.size() < 4) return false;

    int from = block.RotationState();
    if (clockwise) block.Rotate();
    else block.UndoRotation();

    const Position* kicks = block.id == I_BLOCK_ID
        ? (clockwise ? kIClockwise[from] : kICounter[from])
        : (clockwise ? kJlstzClockwise[from] : kJlstzCounter[from]);

    for (int test = 0; test < 5; ++test) {
        const Position& kick = kicks[test];
        block.Move(kick.row, kick.col);
        if (grid.CanPlace(block)) return true;
        block.Move(-kick.row, -kick.col);
    }

    if (clockwise) block.UndoRotation();
    else block.Rotate();
    return false;
}
