// File: src/TetrisAI.h
#pragma once
#include <random>
#include "Grid.h"
#include "Block.h"

enum class AIDifficulty {
    EASY,
    MEDIUM,
    HARD
};

struct HeuristicWeights {
    double aggregateHeight = -0.510066;
    double completeLines   =  0.760666;
    double holes           = -0.356630;
    double bumpiness       = -0.184483;
};

struct AIMove {
    int rotationsNeeded = 0;   // Số lần gọi RotateBlock() (0..3)
    int horizontalSteps = 0;   // < 0: dịch trái, > 0: dịch phải
    double score        = -1e9;
    bool valid          = false;
};

class TetrisAI {
public:
    explicit TetrisAI(HeuristicWeights weights = {});

    // Tìm nước đi tốt nhất cho khối hiện tại (Hard tự bật 1-piece Lookahead)
    AIMove FindBestMove(Grid currentGrid, Block currentBlock, Block nextBlock, AIDifficulty difficulty);

private:
    HeuristicWeights weights;
    std::mt19937 rng;

    bool IsValidPosition(Grid& grid, Block& block) const;
    int SimulateDropAndLock(Grid& simGrid, Block block) const;
    double EvaluateGrid(Grid& grid, int clearedLines) const;
    double EvaluateBestNextMove(Grid& gridAfterFirst, Block nextBlock, int firstCleared) const;
};