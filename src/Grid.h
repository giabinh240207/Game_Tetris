#pragma once
#include <vector>
#include <raylib.h>
#include "Block.h"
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
    bool IsInDangerZone() const;

    // Quy tắc va chạm duy nhất cho cả người chơi lẫn AI:
    // ô phải nằm trong cột hợp lệ, không vượt đáy và không đè ô đã khóa
    // (cho phép nhô lên trên đỉnh lưới, row < 0, như lúc khối vừa sinh).
    bool CanPlace(const Block& block) const;

    // Đẩy toàn bộ lưới lên và chèn `count` hàng rác (chừa trống cột holeCol).
    // Trả về false nếu có ô bị đẩy tràn khỏi đỉnh lưới (thua).
    bool AddGarbageRows(int count, int holeCol);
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
