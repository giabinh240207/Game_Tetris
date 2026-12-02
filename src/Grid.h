#pragma once 
#include <vector>
#include <raylib.h>

using namespace std;

class Grid
{
    public:
        Grid(); 
        void Initialize();
        void Print();
        void Draw();
        int grid[20][20];
    private:
        vector<Color> GetCellColor();  
        int numRows, numColumns;
        int cellSize;
        vector<Color> colors; // mang luu tru mau sac cua cac khoi 

};