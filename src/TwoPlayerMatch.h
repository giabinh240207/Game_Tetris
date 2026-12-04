#pragma once
#include "ControlScheme.h"
#include "VersusMatch.h"

// TWO PLAYERS: hai người chơi chung một bàn phím.
//   P1 (bàn trái) : ← → ↓ di chuyển, ↑ xoay, Command/Control Hard Drop
//   P2 (bàn phải) : A D S di chuyển, W xoay, Space Hard Drop
class TwoPlayerMatch : public VersusMatch {
public:
    explicit TwoPlayerMatch(Game& leftGame);

    const ControlScheme& PlayerOneControls() const { return playerOne; }
    const ControlScheme& PlayerTwoControls() const { return playerTwo; }

protected:
    void ConfigureBoards() override;
    void UpdateRightBoard(float dt) override;

private:
    ControlScheme playerOne = ControlScheme::VersusPlayerOne();
    ControlScheme playerTwo = ControlScheme::VersusPlayerTwo();
};
