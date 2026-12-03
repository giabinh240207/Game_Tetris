#pragma once 
#include <vector>
#include<map>
#include "position.h"
#include "colors.h"


using namespace std;

class Block
{
    public:
        Block();
        void Draw(int offSetX , int offSetY);
        void Move(int row, int col);
        vector<Position> GetCellPosition();
        int id; // ma dinh danh phan biet cac khoi khac nhau
        map<int, vector<Position>> cells;
        void Rotate();
        void UndoRotation(); // hoan tac viec xoay khoi 
        int RotationState() const { return rotationState; }
        Position RotationCenter() const { return {rowOffset + 1, colOffset + 1}; }
    private:
        int cellSize;
        int rotationState;
        vector<Color> colors;
        int rowOffset;
        int colOffset;
};
