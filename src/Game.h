#pragma once
#include <optional>
#include <string>
#include <vector>
#include "Blocks.h"
#include "ControlScheme.h"
#include "Grid.h"
#include "Settings.h"
#include "UIConstants.h"

class AssetManager;

enum class Difficulty { Easy = 0, Normal = 1, Hard = 2 };
enum class LightningColorMode { Block = 0, White = 1, Gray = 2 };

class Game {
public:
    // enableAudio = false: bàn chơi phụ (ví dụ bàn của AI) không mở thiết bị
    // âm thanh, không nạp nhạc/SFX; chỉ bàn chính sở hữu audio.
    explicit Game(bool enableAudio = true);
    ~Game();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    Block GetRandomBlock();
    std::vector<Block> GetAllBlocks();

    void Draw(const AssetManager* assets = nullptr);
    void SetBoardPosition(int x, int y);
    int GetBoardX() const { return boardX; }
    int GetBoardY() const { return boardY; }

    Grid grid;

    void HandleInput();
    // Gán bộ phím riêng (chế độ 2 người); Clear = quay về phím trong Settings
    void SetControlScheme(const ControlScheme& scheme) { controls = scheme; }
    void ClearControlScheme() { controls.reset(); }
    void UpdateLockDelay();
    void SetSettings(const Settings& value);
    void SetMusicTrack(int track);
    void Click();
    void OpenMenu();

    void MoveBlockLeft();
    void MoveBlockRight();
    bool MoveBlockDown();
    void HardDrop();
    void RotateBlock(bool clockwise = true);

    void PrepareTutorial(int lesson, bool continuation = false);
    bool InTutorial() const { return tutorialMode; }

    bool HoldBlock();
    bool HasHeldBlock() const { return hasHold; }
    bool CanHoldBlock() const { return canHold && !paused && !gameOver; }
    const Block& GetCurrentBlock() const { return currentBlock; }
    const Block& GetNextBlock() const { return nextBlock; }
    // Tăng mỗi khi khối đang điều khiển được thay (khóa khối, Hold, Reset)
    int GetPieceCount() const { return pieceCount; }

    // Hàng rác cho chế độ đấu (VersusMatch)
    void ReceiveGarbage(int lines);
    int TakeOutgoingGarbage();
    int GetPendingGarbage() const { return pendingGarbage; }
    const Block& GetHeldBlock() const { return heldBlock; }

    void StartNewGame(Difficulty selected);
    void StartPreviewMode();
    void AdvancePreviewBlock();
    bool PreviewBlockHidden() const { return previewBlockHidden; }
    int PreviewBlockId() const { return currentBlock.id; }

    void TogglePause();
    Difficulty GetDifficulty() const { return difficulty; }
    int GetLinesCleared() const { return linesCleared; }
    int GetLevel() const { return 1 + linesCleared / 5; }
    double GetDropInterval() const;
    // Nhịp rơi (giây/ô) cho một độ khó và level bất kỳ:
    // base(độ khó) × LEVEL_SPEED_FACTOR^(level − 1), không nhanh hơn DROP_INTERVAL_MIN.
    // Mỗi lần level tăng 1, khối rơi nhanh hơn một bậc.
    static double DropIntervalFor(Difficulty level, int speedLevel);
    Vector2 GetShakeOffset() const;

    void CycleLightningColorMode();
    LightningColorMode GetLightningColorMode() const { return lightningColorMode; }

    bool gameOver = false;
    bool paused = false;
    bool holdActivated = false;
    bool hardDropActivated = false;   // Hard Drop vừa được kích hoạt bởi HandleInput()
    int score = 0;
    Music music = {};
    Settings settings;

private:
    void DrawDangerZone(const AssetManager* assets) const;
    bool IsActionDown(Action action, int fallbackWasdKey = 0) const;
    bool IsActionPressed(Action action, int fallbackWasdKey = 0) const;
    bool IsTSpin() const;
    void AwardLockScore(int cleared, bool tSpin);
    bool IsBlockOutSide();
    void LockBlock(bool hardDropped = false);
    bool BlockFits();
    bool BlockFits(const Block& block);
    void Reset();
    void UpdateScore(int lineClear, int moveBlockDown);
    void OnSuccessfulMove();
    bool IsGrounded();

    void ApplyGarbageAttack(int cleared, bool tSpin);

    std::optional<ControlScheme> controls;
    bool audioEnabled = true;
    int pieceCount = 0;
    int pendingGarbage = 0;
    int outgoingGarbage = 0;

    int boardX = UI::BOARD_X;
    int boardY = UI::BOARD_Y;

    std::vector<Block> blocks;
    Block currentBlock;
    Block nextBlock;
    Block heldBlock;
    bool hasHold = false;
    bool canHold = true;
    Difficulty difficulty = Difficulty::Easy;
    int linesCleared = 0;

    int repeatDirection = 0;
    double nextHorizontalRepeat = 0.0;
    double nextSoftDropRepeat = 0.0;

    Sound rotateSound = {};
    Sound clearSound = {};
    Sound clickSound = {};
    Sound popupSound = {};
    Sound lightningSound = {};
    Sound landSound = {};
    Sound tutorialMoveSound = {};
    Sound tutorialRotateSound = {};
    Sound tutorialDropSound = {};
    Sound tutorialClearSound = {};
    Sound tutorialRewardSound = {};
    Sound tutorialHoldSound = {};

    bool tutorialMode = false;
    double lockStartTime = -1.0;
    int lockResets = 0;
    double pausedAt = 0.0;

    std::vector<int> clearEffectRows;
    double clearEffectStartTime = -1.0;
    int clearEffectPoints = 0;
    std::string clearEffectLabel;
    bool lastActionWasRotation = false;
    int combo = -1;
    bool backToBack = false;

    double impactStartTime = -1.0;
    float impactStrength = 0.0f;
    std::vector<Position> impactCells;
    Color impactColor = WHITE;

    Texture2D lightningTexture = {};
    LightningColorMode lightningColorMode = LightningColorMode::Block;
    bool previewMode = false;
    bool previewBlockHidden = false;
    int previewBlockIndex = 0;
    int lightningBlockId = 0;
    int lightningStartRow = 0;
    int lightningEndRow = 0;
    float lightningCenterCol = 0.0f;
    double lightningStartTime = -1.0;
};
