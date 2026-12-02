#include "Grid.h"
#include<iostream>

using namespace std;

Grid::Grid()
{
    numRows = 20;
    numColumns = 10;
    cellSize = 30;
    Initialize();
    colors = GetCellColor();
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

vector<Color> Grid::GetCellColor()
{
    Color cyan    = { 30, 190, 220, 255}; // I
    Color yellow  = {240, 220,  30, 255}; // O (suy ra từ viền vàng)
    Color magenta = {200,  50, 200, 255}; // T
    Color green   = { 50, 200,  50, 255}; // S
    Color red     = {240,  70,  20, 255}; // Z
    Color blue    = { 30,  80, 230, 255}; // J
    Color orange  = {230, 120,  20, 255}; // L
    Color darkGrey = {26,31,40,225}; // màu cho ô trống 

    return {darkGrey,cyan,yellow,magenta,green,red,blue,orange};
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