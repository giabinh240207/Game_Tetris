#include "Grid.h"
#include <algorithm>
#include "AssetManager.h"
#include "colors.h"

Grid::Grid() {
    numRows = UI::GRID_ROWS;
    numColumns = UI::GRID_COLS;
    cellSize = UI::CELL_SIZE;
    Initialize();
    colors = GetCellColors();
}

void Grid::Initialize() {
    for (int row = 0; row < numRows; ++row) {
        for (int col = 0; col < numColumns; ++col) {
            grid[row][col] = 0;
        }
    }
}

void Grid::Draw(int offsetX, int offsetY, const AssetManager* assets) const {
    for (int row = 0; row < numRows; ++row) {
        for (int col = 0; col < numColumns; ++col) {
            int cellValue = grid[row][col];
            float px = static_cast<float>(col * cellSize + offsetX);
            float py = static_cast<float>(row * cellSize + offsetY);
            if (assets != nullptr) {
                assets->DrawBlockTile(cellValue, px, py, static_cast<float>(cellSize));
            } else {
                DrawRectangle(static_cast<int>(px), static_cast<int>(py),
                              cellSize - 1, cellSize - 1, colors[cellValue]);
            }
        }
    }
}

bool Grid::IsCellOutside(int row, int column) const {
    return !(row >= 0 && row < numRows && column >= 0 && column < numColumns);
}

bool Grid::IsCellEmpty(int row, int col) const {
    if (row < 0) return true;
    if (row >= numRows || col < 0 || col >= numColumns) return false;
    return grid[row][col] == 0;
}


bool Grid::IsInDangerZone() const {
    const int dangerRows = std::min(
        UI::DANGER_ZONE_ROWS, numRows
    );

    for (int row = 0; row < dangerRows; ++row) {
        for (int col = 0; col < numColumns; ++col) {
            if (grid[row][col] != 0) {
                return true;
            }
        }
    }

    return false;
}


bool Grid::CanPlace(const Block& block) const {
    for (const Position& item : block.GetCellPosition()) {
        if (item.col < 0 || item.col >= numColumns || item.row >= numRows) return false;
        if (!IsCellEmpty(item.row, item.col)) return false;
    }
    return true;
}

bool Grid::AddGarbageRows(int count, int holeCol) {
    if (count <= 0) return true;
    count = std::min(count, numRows);

    bool overflow = false;
    for (int row = 0; row < count; ++row) {
        for (int col = 0; col < numColumns; ++col) {
            if (grid[row][col] != 0) overflow = true;
        }
    }
    for (int row = 0; row < numRows - count; ++row) {
        for (int col = 0; col < numColumns; ++col) {
            grid[row][col] = grid[row + count][col];
        }
    }
    for (int row = numRows - count; row < numRows; ++row) {
        for (int col = 0; col < numColumns; ++col) {
            grid[row][col] = (col == holeCol) ? 0 : UI::GARBAGE_CELL_ID;
        }
    }
    return !overflow;
}

int Grid::ClearFullRows(std::vector<int>* clearedRows) {
    int completed = 0;
    for (int row = numRows - 1; row >= 0; --row) {
        if (IsRowFull(row)) {
            if (clearedRows != nullptr) clearedRows->push_back(row);
            ClearRow(row);
            completed++;
        } else if (completed > 0) {
            MoveRowDown(row, completed);
        }
    }
    return completed;
}

bool Grid::IsRowFull(int row) const {
    for (int column = 0; column < numColumns; ++column) {
        if (grid[row][column] == 0) {
            return false;
        }
    }
    return true;
}

void Grid::ClearRow(int row) {
    for (int column = 0; column < numColumns; ++column) {
        grid[row][column] = 0;
    }
}

void Grid::MoveRowDown(int row, int numRowsToMove) {
    for (int column = 0; column < numColumns; ++column) {
        grid[row + numRowsToMove][column] = grid[row][column];
        grid[row][column] = 0;
    }
}
