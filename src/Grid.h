#pragma once
#include <vector>
#include <raylib.h>
#include "UIConstants.h"

class AssetManager;

class Grid {
public:
    Grid();
    void Initialize();
    void Draw(int offsetX = UI::BOARD_X, int offsetY = UI::BOARD_Y, const AssetManager* assets = nullptr) const;
    bool IsCellOutside(int row, int column) const;
    int grid[UI::GRID_ROWS][UI::GRID_COLS];
    bool IsCellEmpty(int row, int column) const;
    int ClearFullRows(std::vector<int>* clearedRows = nullptr);
    int getCellSize() const { return cellSize; }

private:
    int numRows;
    int numColumns;
    int cellSize;
    std::vector<Color> colors;
    bool IsRowFull(int row) const;
    void ClearRow(int row);
    void MoveRowDown(int row, int numRowsToMove);
};
