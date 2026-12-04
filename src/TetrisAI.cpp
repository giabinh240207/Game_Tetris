// File: src/TetrisAI.cpp
#include "TetrisAI.h"
#include <cmath>
#include <vector>

static constexpr int GRID_ROWS = 20;
static constexpr int GRID_COLS = 10;

TetrisAI::TetrisAI(HeuristicWeights w)
    : weights(w), rng(std::random_device{}()) {}

bool TetrisAI::IsValidPosition(Grid& grid, Block& block) const {
    std::vector<Position> tiles = block.GetCellPosition();
    for (const Position& item : tiles) {
        if (grid.IsCellOutside(item.row, item.col)) {
            return false;
        }
        if (!grid.IsCellEmpty(item.row, item.col)) {
            return false;
        }
    }
    return true;
}

int TetrisAI::SimulateDropAndLock(Grid& simGrid, Block block) const {
    while (true) {
        block.Move(1, 0);
        if (!IsValidPosition(simGrid, block)) {
            block.Move(-1, 0);
            break;
        }
    }

    std::vector<Position> tiles = block.GetCellPosition();
    for (const Position& item : tiles) {
        if (item.row >= 0 && item.row < GRID_ROWS && item.col >= 0 && item.col < GRID_COLS) {
            simGrid.grid[item.row][item.col] = block.id;
        }
    }
    return simGrid.ClearFullRows();
}

double TetrisAI::EvaluateGrid(Grid& grid, int clearedLines) const {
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

double TetrisAI::EvaluateBestNextMove(Grid& gridAfterFirst, Block nextBlock, int firstCleared) const {
    double bestScore = -1e9;
    int maxRot = (nextBlock.id == 4) ? 1 : 4; // OBlock (id == 4) chỉ cần 1 trạng thái

    for (int rot = 0; rot < maxRot; ++rot) {
        Block rotated = nextBlock;
        bool rotOk = true;
        for (int r = 0; r < rot; ++r) {
            rotated.Rotate();
            if (!IsValidPosition(gridAfterFirst, rotated)) {
                rotOk = false;
                break;
            }
        }
        if (!rotOk) continue;

        // Thử dịch sang trái tối đa (0, -1, -2, ...) rồi sang phải (+1, +2, ...)
        for (int dir : {-1, 1}) {
            Block shifted = rotated;
            int startStep = (dir == -1) ? 0 : 1;
            if (startStep == 1) shifted.Move(0, 1);

            while (IsValidPosition(gridAfterFirst, shifted)) {
                Grid simGrid = gridAfterFirst;
                int cleared2 = SimulateDropAndLock(simGrid, shifted);
                double score = EvaluateGrid(simGrid, firstCleared + cleared2);
                if (score > bestScore) {
                    bestScore = score;
                }
                shifted.Move(0, dir);
            }
        }
    }
    return bestScore;
}

AIMove TetrisAI::FindBestMove(Grid currentGrid, Block currentBlock, Block nextBlock, AIDifficulty difficulty) {
    AIMove bestMove;
    std::uniform_real_distribution<double> easyNoise(-1.8, 1.8);

    int maxRot = (currentBlock.id == 4) ? 1 : 4;

    for (int rot = 0; rot < maxRot; ++rot) {
        Block rotated = currentBlock;
        bool rotOk = true;
        for (int r = 0; r < rot; ++r) {
            rotated.Rotate();
            if (!IsValidPosition(currentGrid, rotated)) {
                rotOk = false;
                break;
            }
        }
        if (!rotOk) continue;

        for (int dir : {-1, 1}) {
            Block shifted = rotated;
            int step = (dir == -1) ? 0 : 1;
            if (step == 1) shifted.Move(0, 1);

            while (IsValidPosition(currentGrid, shifted)) {
                Grid simGrid = currentGrid;
                int cleared = SimulateDropAndLock(simGrid, shifted);

                double score = 0.0;
                if (difficulty == AIDifficulty::HARD) {
                    score = EvaluateBestNextMove(simGrid, nextBlock, cleared);
                    if (score <= -1e8) {
                        score = EvaluateGrid(simGrid, cleared);
                    }
                } else {
                    score = EvaluateGrid(simGrid, cleared);
                    if (difficulty == AIDifficulty::EASY) {
                        score += easyNoise(rng);
                    }
                }

                if (!bestMove.valid || score > bestMove.score) {
                    bestMove.rotationsNeeded = rot;
                    bestMove.horizontalSteps = step;
                    bestMove.score = score;
                    bestMove.valid = true;
                }

                shifted.Move(0, dir);
                step += dir;
            }
        }
    }

    return bestMove;
}