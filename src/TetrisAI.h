// File: src/TetrisAI.h
#pragma once
#include <random>
#include <vector>
#include "Block.h"
#include "Grid.h"

enum class AIDifficulty {
    EASY,
    MEDIUM,
    HARD
};

// Trọng số hàm đánh giá Heuristic (bộ trọng số tối ưu bằng giải thuật di truyền
// thường dùng cho Tetris: chiều cao tổng, số hàng xóa, số lỗ, độ gồ ghề).
struct HeuristicWeights {
    double aggregateHeight = -0.510066;
    double completeLines   =  0.760666;
    double holes           = -0.356630;
    double bumpiness       = -0.184483;
};

// Kết quả tìm kiếm: vị trí ĐÍCH của khối (không phải chuỗi phím),
// nên AIPlayer luôn tự kiểm tra lại trạng thái thật khi thực thi.
struct AIMove {
    int targetRotation = 0;   // Block::RotationState() tại vị trí đặt
    int targetColumn   = 0;   // Cột trái nhất của khối tại vị trí đặt
    double score       = -1e18;
    bool valid         = false;
};

// "Bộ não" AI: Heuristic Search trên mọi vị trí đặt hợp lệ của khối hiện tại.
//  - EASY  : 1 khối, cộng nhiễu ngẫu nhiên vào điểm đánh giá (hay chọn sai)
//  - MEDIUM: 1 khối, chọn vị trí tốt nhất theo heuristic (greedy)
//  - HARD  : 2 khối (khối hiện tại + khối Next, 2-ply lookahead)
class TetrisAI {
public:
    explicit TetrisAI(HeuristicWeights weights = {});

    AIMove FindBestMove(const Grid& grid, const Block& currentBlock,
                        const Block& nextBlock, AIDifficulty difficulty);

    static int LeftmostColumn(const Block& block);

private:
    HeuristicWeights weights;
    std::mt19937 rng;

    // Mọi vị trí (đã xoay + dịch ngang) khối có thể tới được từ vị trí hiện tại,
    // mô phỏng bằng đúng RotationSystem + Grid::CanPlace mà game sử dụng.
    std::vector<Block> EnumeratePlacements(const Grid& grid, const Block& block) const;

    // Thả khối xuống đáy, khóa vào lưới, xóa hàng. Trả về false nếu khối
    // khóa ở trên đỉnh lưới (tương đương thua).
    bool DropAndLock(Grid& grid, const Block& block, int& clearedLines) const;

    double EvaluateGrid(const Grid& grid, int clearedLines) const;
    double BestFollowUpScore(const Grid& gridAfterFirst, const Block& nextBlock, int firstCleared) const;
};
