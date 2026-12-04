// File: src/TetrisAI.cpp
#include "TetrisAI.h"
#include <algorithm>
#include <cstdlib>
#include "RotationSystem.h"
#include "UIConstants.h"

namespace {
constexpr int GRID_ROWS = UI::GRID_ROWS;
constexpr int GRID_COLS = UI::GRID_COLS;
constexpr double TOP_OUT_PENALTY = -1e6;
constexpr double EASY_NOISE = 1.2;
}  // namespace

TetrisAI::TetrisAI(HeuristicWeights w)
    : weights(w), rng(std::random_device{}()) {}

int TetrisAI::LeftmostColumn(const Block& block) {
    int leftmost = GRID_COLS;
    for (const Position& item : block.GetCellPosition()) {
        leftmost = std::min(leftmost, item.col);
    }
    return leftmost;
}

std::vector<Block> TetrisAI::EnumeratePlacements(const Grid& grid, const Block& block) const {
    std::vector<Block> placements;
    if (!grid.CanPlace(block)) return placements;

    // Số lần xoay 0, 1, 2 theo chiều kim đồng hồ; 3 lần = 1 lần ngược chiều
    // (giống cách AIPlayer thực thi). Khối O chỉ có 1 trạng thái.
    int states = static_cast<int>(block.cells.size());
    for (int turns = 0; turns < states; ++turns) {
        Block rotated = block;
        bool ok = true;
        if (turns == 3) {
            ok = RotationSystem::TryRotate(rotated, grid, false);
        } else {
            for (int i = 0; i < turns && ok; ++i) {
                ok = RotationSystem::TryRotate(rotated, grid, true);
            }
        }
        if (!ok) continue;

        placements.push_back(rotated);
        for (int dir : {-1, 1}) {
            Block shifted = rotated;
            while (true) {
                shifted.Move(0, dir);
                if (!grid.CanPlace(shifted)) break;
                placements.push_back(shifted);
            }
        }
    }
    return placements;
}

bool TetrisAI::DropAndLock(Grid& grid, const Block& block, int& clearedLines) const {
    // Tính khoảng rơi trực tiếp trên 4 ô (cùng quy tắc với Grid::CanPlace)
    // thay vì dịch Block từng hàng, để lượt tìm kiếm 2 khối đủ nhanh.
    std::vector<Position> cells = block.GetCellPosition();
    auto fitsAt = [&](int drop) {
        for (const Position& item : cells) {
            int row = item.row + drop;
            if (row >= GRID_ROWS || !grid.IsCellEmpty(row, item.col)) return false;
        }
        return true;
    };
    int drop = 0;
    while (fitsAt(drop + 1)) ++drop;

    bool insideBoard = true;
    for (const Position& item : cells) {
        int row = item.row + drop;
        if (row < 0) {
            insideBoard = false;
            continue;
        }
        grid.grid[row][item.col] = block.id;
    }
    clearedLines = grid.ClearFullRows();
    return insideBoard;
}

double TetrisAI::EvaluateGrid(const Grid& grid, int clearedLines) const {
    int colHeights[GRID_COLS] = {0};
    int holes = 0;

    for (int c = 0; c < GRID_COLS; ++c) {
        bool blockFound = false;
        for (int r = 0; r < GRID_ROWS; ++r) {
            if (grid.grid[r][c] != 0) {
                if (!blockFound) {
                    colHeights[c] = GRID_ROWS - r;
                    blockFound = true;
                }
            } else if (blockFound) {
                holes++;
            }
        }
    }

    int aggregateHeight = 0;
    for (int c = 0; c < GRID_COLS; ++c) {
        aggregateHeight += colHeights[c];
    }

    int bumpiness = 0;
    for (int c = 0; c < GRID_COLS - 1; ++c) {
        bumpiness += std::abs(colHeights[c] - colHeights[c + 1]);
    }

    return weights.aggregateHeight * aggregateHeight
         + weights.completeLines   * clearedLines
         + weights.holes           * holes
         + weights.bumpiness       * bumpiness;
}

double TetrisAI::BestFollowUpScore(const Grid& gridAfterFirst, const Block& nextBlock, int firstCleared) const {
    double best = TOP_OUT_PENALTY;
    bool found = false;
    for (const Block& candidate : EnumeratePlacements(gridAfterFirst, nextBlock)) {
        Grid simGrid = gridAfterFirst;
        int cleared = 0;
        if (!DropAndLock(simGrid, candidate, cleared)) continue;
        double score = EvaluateGrid(simGrid, firstCleared + cleared);
        if (!found || score > best) {
            best = score;
            found = true;
        }
    }
    // Khối Next không còn chỗ đặt an toàn: gần như chắc chắn thua
    return found ? best : TOP_OUT_PENALTY * 0.5;
}

AIMove TetrisAI::FindBestMove(const Grid& grid, const Block& currentBlock,
                              const Block& nextBlock, AIDifficulty difficulty) {
    AIMove bestMove;
    std::uniform_real_distribution<double> easyNoise(-EASY_NOISE, EASY_NOISE);

    for (const Block& candidate : EnumeratePlacements(grid, currentBlock)) {
        Grid simGrid = grid;
        int cleared = 0;
        double score = 0.0;

        if (!DropAndLock(simGrid, candidate, cleared)) {
            score = TOP_OUT_PENALTY;
        } else if (difficulty == AIDifficulty::HARD) {
            score = BestFollowUpScore(simGrid, nextBlock, cleared);
        } else {
            score = EvaluateGrid(simGrid, cleared);
        }

        if (difficulty == AIDifficulty::EASY) {
            score += easyNoise(rng);
        }

        if (!bestMove.valid || score > bestMove.score) {
            bestMove.targetRotation = candidate.RotationState();
            bestMove.targetColumn = LeftmostColumn(candidate);
            bestMove.score = score;
            bestMove.valid = true;
        }
    }

    return bestMove;
}
