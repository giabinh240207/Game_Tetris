#include "Grid.h"
#include<iostream>
#include "colors.h"
using namespace std;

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
            DrawRectangle(col*cellSize+1,row*cellSize+1,cellSize-1,cellSize-1,colors[cellValue]); // toa do x,y chieu cao h va chieu rong w , mau colors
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

bool Grid::IsCellEmpty(int row, int column){ // hàm kiểm tra lứoi có trống hay không 
    if(grid[row][column]==0) return true;
    return false;
}