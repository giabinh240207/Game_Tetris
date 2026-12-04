#pragma once
#include "Game.h"

// Kết quả theo vị trí bàn: Left = bàn trái (P1 / người), Right = bàn phải (P2 / máy)
enum class MatchResult { None, LeftWins, RightWins, Draw };

// Lớp cơ sở (trừu tượng) cho mọi chế độ hai bàn chơi cạnh nhau.
// Phần chung: trọng lực từng bàn, trao đổi hàng rác, tạm dừng, thắng/thua.
// Lớp con chỉ quyết định ai điều khiển mỗi bàn:
//   - AIMatch       : bàn phải do AIPlayer (Heuristic Search) điều khiển
//   - TwoPlayerMatch: cả hai bàn do bàn phím, mỗi bàn một ControlScheme
// Phần vẽ do UIManager đảm nhận.
class VersusMatch {
public:
    explicit VersusMatch(Game& leftGame);
    virtual ~VersusMatch() = default;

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

    // Level dùng để tính tốc độ hiện tại của bàn (mặc định: level của bàn đó)
    virtual int SpeedLevelOf(const Game& board) const { return board.GetLevel(); }

    Game& LeftGame() const { return left; }
    Game& RightGame() { return right; }

    int GarbageSentByLeft() const { return sentByLeft; }
    int GarbageSentByRight() const { return sentByRight; }

protected:
    // Gán bộ phím / bộ điều khiển cho hai bàn trước khi ván bắt đầu
    virtual void ConfigureBoards() = 0;
    virtual void UpdateLeftBoard(float dt);
    virtual void UpdateRightBoard(float dt) = 0;
    // Nhịp rơi của một bàn; mặc định mỗi bàn theo level của chính nó
    virtual double DropIntervalOf(const Game& board) const;

    // Bàn do người điều khiển: đọc phím rồi áp trọng lực
    void DriveHumanBoard(Game& board, double& dropTimer, float dt);
    // Trọng lực + lock delay; resetTimer = true khi khối vừa được thay
    void ApplyGravity(Game& board, double& dropTimer, float dt, bool resetTimer);

    Game& left;
    Game right{false};   // Bàn phải không mở audio riêng
    Difficulty difficulty = Difficulty::Normal;
    double leftDropTimer = 0.0;
    double rightDropTimer = 0.0;

private:
    void ExchangeGarbage();
    void CheckResult();

    MatchResult result = MatchResult::None;
    bool paused = false;
    double elapsedSeconds = 0.0;
    int sentByLeft = 0;
    int sentByRight = 0;
};
