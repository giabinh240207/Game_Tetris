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
    Print();
}

void Grid::Initialize()
{
    for(int row = 0; row < numRows ; row++){
        for(int col = 0; col<numColumns;col++){
            grid[row][col]=0;  //khơi tạo các ô trong mảng bằng 0
        }
    }
}

void Grid::Print()
{
    for(int row =0; row<numRows;row++){
        for(int col = 0; col<numColumns ; col++){
            cout<<grid[row][col] << " ";
        }
        cout << '\n';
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