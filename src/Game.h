#pragma once
#include "Grid.h"
#include "Blocks.cpp"
#include "Settings.h"
#include "GameStatistics.h"

enum class Difficulty { Easy = 0, Normal = 1, Hard = 2 };
enum class LightningColorMode { Block = 0, White = 1, Gray = 2 };

class Game{
    public:
        Game();
        ~Game();
        Block GetRandomBlock();
        vector<Block> GetAllBlocks();
        void Draw();
        Grid grid;
        void HandleInput();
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
        void StartNewGame(Difficulty selected);
        void StartPreviewMode();
        void AdvancePreviewBlock();
        bool PreviewBlockHidden() const { return previewBlockHidden; }
        int PreviewBlockId() const { return currentBlock.id; }
        void TogglePause();
        Difficulty GetDifficulty() const { return difficulty; }
        int GetLinesCleared() const { return linesCleared; }
        int GetLevel() const { return 1 + linesCleared / 10; }
        const GameStatistics& GetStatistics() const
        {
            return statistics;
        }

        void UpdateStatisticsTime(double deltaTime)
        {
            if (!paused && !gameOver) {
                statistics.UpdateTime(deltaTime);
            }
        }

        double GetDropInterval() const;
        Vector2 GetShakeOffset() const;
        void CycleLightningColorMode();
        LightningColorMode GetLightningColorMode() const { return lightningColorMode; }
        bool gameOver = false;
        bool paused = false;
        bool holdActivated = false;
        int score; // tinh diem 
        Music music;
        Settings settings;


    private: 
        GameStatistics statistics;
        bool IsBoardEmpty() const;
        bool IsTSpin() const;
        void AwardLockScore(int cleared, bool tSpin);
        bool IsBlockOutSide();
        vector<Block> blocks; 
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
        void LockBlock(bool hardDropped = false);
        bool BlockFits();
        bool BlockFits(Block block);
        void Reset();
        void UpdateScore(int LineClear, int moveBlockDown); // Cập nhật điểm khi có số dòng bị xoá và số khối block khi rơi xuống 
        Sound rotateSound;
        Sound clearSound;
        Sound clickSound;
        Sound popupSound;
        Sound lightningSound;
        Sound landSound;
        Sound tutorialMoveSound;
        Sound tutorialRotateSound;
        Sound tutorialDropSound;
        Sound tutorialClearSound;
        Sound tutorialRewardSound;
        Sound tutorialHoldSound;
        bool tutorialMode = false;
        double lockStartTime = -1.0;
        int lockResets = 0;
        bool lockTimerPaused = false;
        double pausedAt = 0.0;
        void OnSuccessfulMove();
        bool IsGrounded();
        vector<int> clearEffectRows;
        double clearEffectStartTime = -1.0;
        int clearEffectPoints = 0;
        std::string clearEffectLabel;
        bool lastActionWasRotation = false;
        int combo = -1;
        bool backToBack = false;
        double impactStartTime = -1.0;
        float impactStrength = 0.0f;
        vector<Position> impactCells;
        Color impactColor = WHITE;
        Texture2D lightningTexture = {};
        LightningColorMode lightningColorMode = LightningColorMode::Block;
        bool previewMode = false;
        bool previewBlockHidden = false;
        int previewBlockIndex = 0;
        int lightningBlockId = 0;
        int lightningStartRow = 0;
        int lightningEndRow = 0;
        float lightningCenterCol = 0;
        double lightningStartTime = -1.0;
};
