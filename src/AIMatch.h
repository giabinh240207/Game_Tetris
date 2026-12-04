#pragma once
#include "AIPlayer.h"
#include "VersusMatch.h"

// PLAY VS AI: bàn trái là người chơi (phím trong Settings),
// bàn phải do AIPlayer điều khiển bằng thuật toán Heuristic Search.
class AIMatch : public VersusMatch {
public:
    explicit AIMatch(Game& playerGame);

    const AIPlayer& Bot() const { return bot; }
    static AIDifficulty ToAIDifficulty(Difficulty level);

protected:
    void ConfigureBoards() override;
    void UpdateRightBoard(float dt) override;

private:
    AIPlayer bot;
};
