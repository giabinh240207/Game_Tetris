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
        int score; // tinh diem 
    private: 
        void RotateBlock();
        bool IsBlockOutSide();
        vector<Block> blocks; 
        Block currentBlock;
        Block nextBlock;
        void LockBlock();
        bool BlockFits();
        void Reset();
        void UpdateScore(int LineClear, int moveBlockDown); // Cập nhật điểm khi có số dòng bị xoá và số khối block khi rơi xuống 
};