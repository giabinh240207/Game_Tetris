#pragma once
#include "AIPlayer.h"
#include "Game.h"

enum class MatchResult { None, PlayerWins, CpuWins, Draw };

// "Trọng tài" của chế độ PLAY VS AI: hai bàn chơi cạnh nhau.
//  - Bàn trái: Game của người chơi (dùng chung đối tượng Game có âm thanh).
//  - Bàn phải: Game riêng của máy (không âm thanh), do AIPlayer điều khiển.
// Lớp này lo trọng lực của cả hai bàn, trao đổi hàng rác và xác định thắng/thua;
// phần vẽ do UIManager đảm nhận.
class VersusMatch {
public:
    explicit VersusMatch(Game& playerGame);

    VersusMatch(const VersusMatch&) = delete;
    VersusMatch& operator=(const VersusMatch&) = delete;

    void Start(Difficulty level);
    void Update();
    void TogglePause();

    bool IsPaused() const { return paused; }
    bool IsOver() const { return result != MatchResult::None; }
    MatchResult GetResult() const { return result; }
    Difficulty GetDifficulty() const { return difficulty; }
    double GetElapsedSeconds() const { return elapsedSeconds; }

    Game& PlayerGame() const { return player; }
    Game& CpuGame() { return cpu; }
    const AIPlayer& Bot() const { return bot; }

    int GarbageSentByPlayer() const { return sentByPlayer; }
    int GarbageSentByCpu() const { return sentByCpu; }

    static AIDifficulty ToAIDifficulty(Difficulty level);

private:
    void UpdatePlayer(float dt);
    void UpdateCpu(float dt);
    void ExchangeGarbage();
    void CheckResult();

    Game& player;
    Game cpu{false};
    AIPlayer bot;

    Difficulty difficulty = Difficulty::Normal;
    MatchResult result = MatchResult::None;
    bool paused = false;
    double elapsedSeconds = 0.0;
    double playerDropTimer = 0.0;
    double cpuDropTimer = 0.0;
    int sentByPlayer = 0;
    int sentByCpu = 0;
};
