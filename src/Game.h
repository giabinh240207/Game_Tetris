#pragma once
#include "Grid.h"
#include "Blocks.cpp"

class Game{
    public:
        Game();
        ~Game();
        Block GetRandomBlock();
        vector<Block> GetAllBlocks();
        void Draw();
        Grid grid;
        void HandleInput();
        void MoveBlockLeft();
        void MoveBlockRight();
        bool MoveBlockDown();
        void HardDrop();
        bool HoldBlock();
        bool HasHeldBlock() const { return hasHold; }
        bool CanHoldBlock() const { return canHold && !paused && !gameOver; }
        bool gameOver = false;
        bool paused = false;
        bool holdActivated = false;
        int score; // tinh diem 
        Music music;


    private: 
        void RotateBlock();
        bool IsBlockOutSide();
        vector<Block> blocks; 
        Block currentBlock;
        Block nextBlock;
        Block heldBlock;
        bool hasHold = false;
        bool canHold = true;
        int repeatDirection = 0;
        double nextHorizontalRepeat = 0.0;
        double nextSoftDropRepeat = 0.0;
        void LockBlock();
        bool BlockFits();
        bool BlockFits(Block block);
        void Reset();
        void UpdateScore(int LineClear, int moveBlockDown); // Cập nhật điểm khi có số dòng bị xoá và số khối block khi rơi xuống 
        Sound rotateSound;
        Sound clearSound;
        vector<int> clearEffectRows;
        double clearEffectStartTime = -1.0;
        int clearEffectPoints = 0;
};
