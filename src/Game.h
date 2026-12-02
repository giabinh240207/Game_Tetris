#pragma once
#include "Grid.h"
#include "Blocks.cpp"

class Game{
    public:
        Game();
        Block GetRandomBlock();
        vector<Block> GetAllBlocks();
        void Draw();
        Grid grid;
        void HandleInput();

        void MoveBlockLeft();

        void MoveBlockRight();

        void MoveBlockDown();
        bool gameOver = false;

    private: 
        void RotateBlock();
        bool IsBlockOutSide();
        vector<Block> blocks; 
        Block currentBlock;
        Block nextBlock;
        void LockBlock();
        bool BlockFits();
        void Reset();
};