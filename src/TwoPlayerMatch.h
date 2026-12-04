#pragma once
#include "ControlScheme.h"
#include "VersusMatch.h"

// TWO PLAYERS: hai người chơi chung một bàn phím.
//   P1 (bàn trái) : ← → ↓ di chuyển, ↑ xoay, Command/Control Hard Drop
//   P2 (bàn phải) : A D S di chuyển, W xoay, Space Hard Drop
// Không chọn độ khó: luôn bắt đầu ở tốc độ Medium. Hai bàn dùng CHUNG một
// level tốc độ = level cao nhất của hai người; ai lên level thì cả hai cùng nhanh hơn.
class TwoPlayerMatch : public VersusMatch {
public:
    static constexpr Difficulty BASE_SPEED = Difficulty::Normal;

    explicit TwoPlayerMatch(Game& leftGame);

    int SharedSpeedLevel() const;
    int SpeedLevelOf(const Game& board) const override;
    // true trong ~1.5 giây sau khi level tốc độ chung vừa tăng (để UI báo "SPEED UP")
    bool JustSpedUp() const { return GetElapsedSeconds() - speedUpAt < 1.5; }

    const ControlScheme& PlayerOneControls() const { return playerOne; }
    const ControlScheme& PlayerTwoControls() const { return playerTwo; }

protected:
    void ConfigureBoards() override;
    void UpdateRightBoard(float dt) override;

private:
    ControlScheme playerOne = ControlScheme::VersusPlayerOne();
    ControlScheme playerTwo = ControlScheme::VersusPlayerTwo();
    int lastSharedLevel = 1;
    double speedUpAt = -10.0;
};
