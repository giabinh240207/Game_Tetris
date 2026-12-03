#include "Block.h"
#include<vector>

using namespace std;
Block::Block(){
    cellSize = 30;
    rotationState =0;
    colors = GetCellColors();
    rowOffset =0;
    colOffset =0;
}

void Block::Draw(int offsetX, int offsetY)
{
    std::vector<Position> tiles = GetCellPosition();
    for (Position item : tiles)
    {
        DrawRectangle(item.col * cellSize + offsetX,
                      item.row * cellSize + offsetY,
                      cellSize - 1, cellSize - 1,
                      colors[id]);
    }
}
void Block::Move(int row, int col){
    rowOffset += row;
    colOffset += col;
}

vector<Position> Block::GetCellPosition()
{
    vector<Position> tiles = cells[rotationState];
    vector<Position> moveTiles;
    for(Position item : tiles){
        Position newPos = Position(item.row + rowOffset, item.col+colOffset);
        moveTiles.push_back(newPos);
    }
    return moveTiles;
}

void Block::Rotate()
{
    rotationState++;
    if(rotationState== (int)cells.size()) // ep kieu int 
    {
        rotationState =0;
    }
}

void Block::UndoRotation(){
    rotationState--;
    if(rotationState == -1) rotationState = cells.size()-1;  
}

