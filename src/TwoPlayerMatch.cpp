#include "TwoPlayerMatch.h"
#include <algorithm>

TwoPlayerMatch::TwoPlayerMatch(Game& leftGame) : VersusMatch(leftGame) {}

void TwoPlayerMatch::ConfigureBoards() {
    left.SetControlScheme(playerOne);
    right.SetControlScheme(playerTwo);

    // P2 cũng được rung hình theo Settings như P1
    Settings rightSettings = right.settings;
    rightSettings.shake = left.settings.shake;
    right.SetSettings(rightSettings);
}

int TwoPlayerMatch::SharedSpeedLevel() const {
    return std::max(left.GetLevel(), right.GetLevel());
}

int TwoPlayerMatch::SpeedLevelOf(const Game& /*board*/) const {
    return SharedSpeedLevel();
}

void TwoPlayerMatch::UpdateRightBoard(float dt) {
    DriveHumanBoard(right, rightDropTimer, dt);
}
