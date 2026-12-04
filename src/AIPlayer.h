#pragma once
#include "Game.h"
#include "TetrisAI.h"

// Nhịp thao tác của máy theo độ khó (giây)
struct AIProfile {
    double thinkDelay = 0.25;      // Chờ "suy nghĩ" sau khi khối mới xuất hiện
    double actionInterval = 0.09;  // Khoảng cách giữa 2 thao tác xoay/dịch
    double dropInterval = 0.05;    // Nhịp Soft Drop (khi không dùng Hard Drop)
    bool hardDrop = true;          // true: Hard Drop khi tới đích; false: Soft Drop
};

// "Đôi tay" của máy: lấy nước đi từ TetrisAI rồi điều khiển một đối tượng Game
// bằng đúng các thao tác người chơi có (RotateBlock, MoveBlockLeft/Right,
// MoveBlockDown, HardDrop). Mỗi bước đều kiểm tra lại trạng thái thật của khối,
// nên trọng lực hay wall kick có làm khối lệch đi thì máy vẫn tự sửa được.
class AIPlayer {
public:
    AIPlayer() = default;

    void Reset(AIDifficulty level);
    void Update(Game& game, float deltaSeconds);

    AIDifficulty GetDifficulty() const { return difficulty; }
    bool IsThinking() const { return thinking; }
    static AIProfile ProfileFor(AIDifficulty level);

private:
    void Plan(const Game& game);
    void Step(Game& game);
    void HandleFailedAction(Game& game);

    static constexpr int MAX_REPLANS = 2;

    TetrisAI brain;
    AIDifficulty difficulty = AIDifficulty::MEDIUM;
    AIProfile profile;
    AIMove plan;

    int trackedPiece = -1;
    double timer = 0.0;
    int replans = 0;
    bool thinking = false;
};
