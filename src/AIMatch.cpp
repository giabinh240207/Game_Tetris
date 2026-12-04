#include "AIMatch.h"

AIMatch::AIMatch(Game& playerGame) : VersusMatch(playerGame) {}

AIDifficulty AIMatch::ToAIDifficulty(Difficulty level) {
    switch (level) {
        case Difficulty::Easy:   return AIDifficulty::EASY;
        case Difficulty::Normal: return AIDifficulty::MEDIUM;
        case Difficulty::Hard:   return AIDifficulty::HARD;
    }
    return AIDifficulty::MEDIUM;
}

void AIMatch::ConfigureBoards() {
    left.ClearControlScheme();    // người chơi dùng phím trong Settings
    right.ClearControlScheme();   // máy không đọc bàn phím
    bot.Reset(ToAIDifficulty(difficulty));
}

void AIMatch::UpdateRightBoard(float dt) {
    int pieceBefore = right.GetPieceCount();
    bot.Update(right, dt);
    ApplyGravity(right, rightDropTimer, dt, right.GetPieceCount() != pieceBefore);
}
