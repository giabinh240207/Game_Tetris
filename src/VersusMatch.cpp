#include "VersusMatch.h"
#include "UIConstants.h"

VersusMatch::VersusMatch(Game& playerGame) : player(playerGame) {}

AIDifficulty VersusMatch::ToAIDifficulty(Difficulty level) {
    switch (level) {
        case Difficulty::Easy:   return AIDifficulty::EASY;
        case Difficulty::Normal: return AIDifficulty::MEDIUM;
        case Difficulty::Hard:   return AIDifficulty::HARD;
    }
    return AIDifficulty::MEDIUM;
}

void VersusMatch::Start(Difficulty level) {
    difficulty = level;
    result = MatchResult::None;
    paused = false;
    elapsedSeconds = 0.0;
    playerDropTimer = 0.0;
    cpuDropTimer = 0.0;
    sentByPlayer = 0;
    sentByCpu = 0;

    player.SetBoardPosition(UI::VERSUS_PLAYER_BOARD_X, UI::VERSUS_BOARD_Y);
    player.StartNewGame(level);

    // Bàn của máy dùng cùng luật nhưng tắt âm thanh và rung hình
    Settings cpuSettings = player.settings;
    cpuSettings.music = false;
    cpuSettings.effects = false;
    cpuSettings.shake = false;
    cpu.SetSettings(cpuSettings);
    cpu.SetBoardPosition(UI::VERSUS_CPU_BOARD_X, UI::VERSUS_BOARD_Y);
    cpu.StartNewGame(level);

    bot.Reset(ToAIDifficulty(level));
}

void VersusMatch::TogglePause() {
    if (IsOver()) return;
    paused = !paused;
    if (player.paused != paused) player.TogglePause();
    if (cpu.paused != paused) cpu.TogglePause();
}

void VersusMatch::Update() {
    if (paused || IsOver()) return;

    float dt = GetFrameTime();
    elapsedSeconds += dt;

    UpdatePlayer(dt);
    UpdateCpu(dt);
    ExchangeGarbage();
    CheckResult();
}

void VersusMatch::UpdatePlayer(float dt) {
    bool hardDropPressed = IsKeyPressed(player.settings.keys[static_cast<int>(Action::Drop)]);
    player.HandleInput();

    playerDropTimer += dt;
    if (hardDropPressed || player.holdActivated) {
        playerDropTimer = 0.0;
    } else if (playerDropTimer >= player.GetDropInterval()) {
        playerDropTimer = 0.0;
        player.MoveBlockDown();
    }
    player.UpdateLockDelay();
}

void VersusMatch::UpdateCpu(float dt) {
    int pieceBefore = cpu.GetPieceCount();
    bot.Update(cpu, dt);

    cpuDropTimer += dt;
    if (cpu.GetPieceCount() != pieceBefore) {
        cpuDropTimer = 0.0;
    } else if (cpuDropTimer >= cpu.GetDropInterval()) {
        cpuDropTimer = 0.0;
        cpu.MoveBlockDown();
    }
    cpu.UpdateLockDelay();
}

void VersusMatch::ExchangeGarbage() {
    int fromPlayer = player.TakeOutgoingGarbage();
    if (fromPlayer > 0) {
        cpu.ReceiveGarbage(fromPlayer);
        sentByPlayer += fromPlayer;
    }
    int fromCpu = cpu.TakeOutgoingGarbage();
    if (fromCpu > 0) {
        player.ReceiveGarbage(fromCpu);
        sentByCpu += fromCpu;
    }
}

void VersusMatch::CheckResult() {
    if (player.gameOver && cpu.gameOver) result = MatchResult::Draw;
    else if (player.gameOver) result = MatchResult::CpuWins;
    else if (cpu.gameOver) result = MatchResult::PlayerWins;
}
