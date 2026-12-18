#include "Block.h"
#include <algorithm>
#include "AssetManager.h"
#include "UIConstants.h"

Block::Block() {
    id = 0;
    cellSize = UI::CELL_SIZE;
    rotationState = 0;
    colors = GetCellColors();
    rowOffset = 0;
    colOffset = 0;
}

void Block::Draw(int offsetX, int offsetY, const AssetManager* assets) const {
    std::vector<Position> tiles = GetCellPosition();
    for (const Position& item : tiles) {
        float px = static_cast<float>(item.col * cellSize + offsetX);
        float py = static_cast<float>(item.row * cellSize + offsetY);
        if (assets != nullptr) {
            assets->DrawBlockTile(id, px, py, static_cast<float>(cellSize));
        } else {
            DrawRectangle(static_cast<int>(px), static_cast<int>(py),
                          cellSize - 1, cellSize - 1, colors[id]);
        }
    }
}

void Block::DrawCentered(Rectangle bounds, const AssetManager* assets, float tileSize, Color tint) const {
    auto it = cells.find(0);
    if (it == cells.end() || it->second.empty()) {
        return;
    }
    const std::vector<Position>& shape = it->second;
    int minRow = shape.front().row;
    int maxRow = shape.front().row;
    int minCol = shape.front().col;
    int maxCol = shape.front().col;
    for (const Position& p : shape) {
        minRow = std::min(minRow, p.row);
        maxRow = std::max(maxRow, p.row);
        minCol = std::min(minCol, p.col);
        maxCol = std::max(maxCol, p.col);
    }

    float shapeW = static_cast<float>(maxCol - minCol + 1) * tileSize;
    float shapeH = static_cast<float>(maxRow - minRow + 1) * tileSize;
    float startX = bounds.x + (bounds.width - shapeW) * 0.5f;
    float startY = bounds.y + (bounds.height - shapeH) * 0.5f;

    for (const Position& p : shape) {
        float px = startX + static_cast<float>(p.col - minCol) * tileSize;
        float py = startY + static_cast<float>(p.row - minRow) * tileSize;
        if (assets != nullptr) {
            assets->DrawBlockTile(id, px, py, tileSize, tint);
        } else {
            DrawRectangleRec({px, py, tileSize - 1.0f, tileSize - 1.0f}, colors[id]);
        }
    }
}

void Block::Move(int row, int col) {
    rowOffset += row;
    colOffset += col;
}

std::vector<Position> Block::GetCellPosition() const {
    std::vector<Position> moveTiles;
    auto it = cells.find(rotationState);
    if (it == cells.end()) {
        return moveTiles;
    }
    moveTiles.reserve(it->second.size());
    for (const Position& item : it->second) {
        moveTiles.emplace_back(item.row + rowOffset, item.col + colOffset);
    }
    return moveTiles;
}

void Block::Rotate() {
    if (cells.empty()) return;
    rotationState++;
    if (rotationState == static_cast<int>(cells.size())) {
        rotationState = 0;
    }
}

void Block::UndoRotation() {
    if (cells.empty()) return;
    rotationState--;
    if (rotationState == -1) {
        rotationState = static_cast<int>(cells.size()) - 1;
    }
}

void Block::GenerateRotations(int boxSize) {
    auto it = cells.find(0);
    if (it == cells.end()) return;

    // Matrix 90-degree clockwise rotation inside boxSize x boxSize:
    // (row, col) -> (col, boxSize - 1 - row)
    for (int state = 1; state < 4; ++state) {
        const std::vector<Position>& prev = cells[state - 1];
        std::vector<Position> rotated;
        rotated.reserve(prev.size());
        for (const Position& p : prev) {
            rotated.emplace_back(p.col, boxSize - 1 - p.row);
        }
        cells[state] = std::move(rotated);
    }
}
