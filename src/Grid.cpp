#include "Grid.h"
#include<iostream>
#include "colors.h"
using namespace std;

// lay gia tri trong private 
int Grid::getCellSize(){
    return cellSize;
}

Grid::Grid()
{
    numRows = 20;
    numColumns = 10;
    cellSize = 30;
    Initialize();
    colors = GetCellColors();
}

void Grid::Initialize()
{
    for(int row = 0; row < numRows ; row++){
        for(int col = 0; col<numColumns;col++){
            grid[row][col]=0;  //khơi tạo các ô trong mảng bằng 0
        }
    }
}

void Grid::Draw()
{
    for(int row=0; row<numRows ; row++){
        for(int col = 0; col < numColumns ; col ++){
            int cellValue = grid[row][col]; 
            DrawRectangle(col*cellSize+11,row*cellSize+11,cellSize-1,cellSize-1,colors[cellValue]); // toa do x,y chieu cao h va chieu rong w , mau colors
        }
    }
}
bool Grid::IsCellOutside(int row, int column)
{
    if (row >= 0 && row < numRows && column >= 0 && column < numColumns)
    {
        return false;
    }
    return true;
}

bool Grid::IsCellEmpty(int row, int col)
{
    if (row < 0) return true;      // phía trên lưới: luôn trống, không đụng đến mảng
    return grid[row][col] == 0;
}

int Grid::ClearFullRows(vector<int>* clearedRows){
    int completed = 0;
    for (int row = numRows - 1; row >= 0; row--)
    {
        if (IsRowFull(row))
        {
            if (clearedRows != nullptr) clearedRows->push_back(row);
            ClearRow(row);
            completed++;
        }
        else if (completed > 0)
        {
            MoveRowDown(row, completed);
        }
    }
    return completed;
}



bool Grid::IsRowFull(int row){
     for (int column = 0; column < numColumns; column++)
    {
        if (grid[row][column] == 0)
        {
            return false;
        }
    }
    return true;
}

void Grid::ClearRow(int row)
{
    for (int column = 0; column < numColumns; column++)
    {
        grid[row][column] = 0;
    }
}


void Grid::MoveRowDown(int row, int numRows){
    for(int columns = 0; columns<numColumns ; columns++){
        grid[row + numRows][columns] = grid[row][columns];
        grid[row][columns] = 0;
    }
}
