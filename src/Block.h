#pragma once
#include <map>
#include <vector>
#include <raylib.h>
#include "position.h"
#include "colors.h"

class AssetManager;

class Block {
public:
    Block();
    void Draw(int offsetX, int offsetY, const AssetManager* assets = nullptr) const;
    void DrawCentered(Rectangle bounds, const AssetManager* assets, float tileSize = 24.0f, Color tint = WHITE) const;
    void Move(int row, int col);
    std::vector<Position> GetCellPosition() const;
    int id;
    std::map<int, std::vector<Position>> cells;
    void Rotate();
    void UndoRotation();
    int RotationState() const { return rotationState; }
    Position RotationCenter() const { return {rowOffset + 1, colOffset + 1}; }

protected:
    void GenerateRotations(int boxSize);

private:
    int cellSize;
    int rotationState;
    std::vector<Color> colors;
    int rowOffset;
    int colOffset;
};
