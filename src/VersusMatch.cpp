#include "VersusMatch.h"
#include "UIConstants.h"

VersusMatch::VersusMatch(Game& leftGame) : left(leftGame) {}

void VersusMatch::Start(Difficulty level) {
    difficulty = level;
    result = MatchResult::None;
    paused = false;
    elapsedSeconds = 0.0;
    leftDropTimer = 0.0;
    rightDropTimer = 0.0;
    sentByLeft = 0;
    sentByRight = 0;

    // Bàn phải dùng cùng luật với bàn trái nhưng không phát âm thanh
    Settings rightSettings = left.settings;
    rightSettings.music = false;
    rightSettings.effects = false;
    rightSettings.shake = false;
    right.SetSettings(rightSettings);

    ConfigureBoards();

    left.SetBoardPosition(UI::VERSUS_PLAYER_BOARD_X, UI::VERSUS_BOARD_Y);
    left.StartNewGame(level);
    right.SetBoardPosition(UI::VERSUS_CPU_BOARD_X, UI::VERSUS_BOARD_Y);
    right.StartNewGame(level);
}

void VersusMatch::TogglePause() {
    if (IsOver()) return;
    paused = !paused;
    if (left.paused != paused) left.TogglePause();
    if (right.paused != paused) right.TogglePause();
}

void VersusMatch::Update() {
    if (paused || IsOver()) return;

    float dt = GetFrameTime();
    elapsedSeconds += dt;

    UpdateLeftBoard(dt);
    UpdateRightBoard(dt);
    ExchangeGarbage();
    CheckResult();
}

void VersusMatch::UpdateLeftBoard(float dt) {
    DriveHumanBoard(left, leftDropTimer, dt);
}

void VersusMatch::DriveHumanBoard(Game& board, double& dropTimer, float dt) {
    board.HandleInput();
    ApplyGravity(board, dropTimer, dt, board.hardDropActivated || board.holdActivated);
}

void VersusMatch::ApplyGravity(Game& board, double& dropTimer, float dt, bool resetTimer) {
    dropTimer += dt;
    if (resetTimer) {
        dropTimer = 0.0;
    } else if (dropTimer >= DropIntervalOf(board)) {
        dropTimer = 0.0;
        board.MoveBlockDown();
    }
    board.UpdateLockDelay();
}

double VersusMatch::DropIntervalOf(const Game& board) const {
    return Game::DropIntervalFor(difficulty, SpeedLevelOf(board));
}

void VersusMatch::ExchangeGarbage() {
    int fromLeft = left.TakeOutgoingGarbage();
    if (fromLeft > 0) {
        right.ReceiveGarbage(fromLeft);
        sentByLeft += fromLeft;
    }
    int fromRight = right.TakeOutgoingGarbage();
    if (fromRight > 0) {
        left.ReceiveGarbage(fromRight);
        sentByRight += fromRight;
    }
}

void VersusMatch::CheckResult() {
    if (left.gameOver && right.gameOver) result = MatchResult::Draw;
    else if (left.gameOver) result = MatchResult::RightWins;
    else if (right.gameOver) result = MatchResult::LeftWins;
}
