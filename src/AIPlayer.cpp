#include "AIPlayer.h"

AIProfile AIPlayer::ProfileFor(AIDifficulty level) {
    switch (level) {
        case AIDifficulty::EASY:   return {0.45, 0.16, 0.06, false};
        case AIDifficulty::MEDIUM: return {0.25, 0.09, 0.05, true};
        case AIDifficulty::HARD:   return {0.10, 0.045, 0.04, true};
    }
    return {};
}

void AIPlayer::Reset(AIDifficulty level) {
    difficulty = level;
    profile = ProfileFor(level);
    plan = {};
    trackedPiece = -1;
    timer = 0.0;
    replans = 0;
    thinking = false;
}

void AIPlayer::Update(Game& game, float deltaSeconds) {
    if (game.gameOver || game.paused) return;

    // Khối mới xuất hiện -> bắt đầu "suy nghĩ" lại từ đầu
    if (game.GetPieceCount() != trackedPiece) {
        trackedPiece = game.GetPieceCount();
        plan = {};
        replans = 0;
        thinking = true;
        timer = profile.thinkDelay;
    }

    timer -= deltaSeconds;
    if (timer > 0.0) return;

    if (thinking) {
        Plan(game);
        thinking = false;
        timer = profile.actionInterval;
        return;
    }

    Step(game);
}

void AIPlayer::Plan(const Game& game) {
    plan = brain.FindBestMove(game.grid, game.GetCurrentBlock(), game.GetNextBlock(), difficulty);
}

void AIPlayer::Step(Game& game) {
    timer = profile.actionInterval;
    if (!plan.valid) {
        game.HardDrop();
        return;
    }

    const Block& block = game.GetCurrentBlock();

    // 1) Xoay tới trạng thái đích (3 nấc theo chiều kim đồng hồ = 1 nấc ngược chiều)
    int rotation = block.RotationState();
    if (rotation != plan.targetRotation) {
        int turns = (plan.targetRotation - rotation + 4) % 4;
        game.RotateBlock(turns != 3);
        if (game.GetCurrentBlock().RotationState() == rotation) HandleFailedAction(game);
        return;
    }

    // 2) Dịch ngang tới cột đích
    int column = TetrisAI::LeftmostColumn(block);
    if (column != plan.targetColumn) {
        if (column > plan.targetColumn) game.MoveBlockLeft();
        else game.MoveBlockRight();
        if (TetrisAI::LeftmostColumn(game.GetCurrentBlock()) == column) HandleFailedAction(game);
        return;
    }

    // 3) Đã đúng vị trí -> thả khối
    if (profile.hardDrop) {
        game.HardDrop();
    } else {
        game.MoveBlockDown();
        timer = profile.dropInterval;
    }
}

void AIPlayer::HandleFailedAction(Game& game) {
    // Đường đi bị chặn (thường do khối đã rơi thấp hơn lúc tính toán):
    // tính lại từ vị trí hiện tại, quá số lần cho phép thì thả luôn.
    if (replans < MAX_REPLANS) {
        ++replans;
        Plan(game);
    } else {
        game.HardDrop();
    }
}
