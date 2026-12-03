#pragma once 
#include <vector>
#include <raylib.h>

using namespace std;

class Grid
{
    public:
        Grid(); 
        void Initialize();
        void Draw();
        bool IsCellOutside(int row, int column);
        int grid[20][20];
        bool IsCellEmpty(int row, int column);
        int ClearFullRows(vector<int>* clearedRows = nullptr);
        // lay gia tri tu private
        int getCellSize();
    private:
        int numRows, numColumns;
        int cellSize;
        vector<Color> colors; // mang luu tru mau sac cua cac khoi 
        bool IsRowFull(int row); 
        void ClearRow(int row); 
        void MoveRowDown(int row, int numRows);
};
