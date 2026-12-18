#include "Blocks.h"

LBlock::LBlock() {
    id = 1;
    cells[0] = {Position(0, 2), Position(1, 0), Position(1, 1), Position(1, 2)};
    GenerateRotations(3);
    Move(0, 3);
}

JBlock::JBlock() {
    id = 2;
    cells[0] = {Position(0, 0), Position(1, 0), Position(1, 1), Position(1, 2)};
    GenerateRotations(3);
    Move(0, 3);
}

IBlock::IBlock() {
    id = 3;
    cells[0] = {Position(1, 0), Position(1, 1), Position(1, 2), Position(1, 3)};
    GenerateRotations(4);
    Move(-1, 3);
}

OBlock::OBlock() {
    id = 4;
    cells[0] = {Position(0, 0), Position(0, 1), Position(1, 0), Position(1, 1)};
    Move(0, 4);
}

SBlock::SBlock() {
    id = 5;
    cells[0] = {Position(0, 1), Position(0, 2), Position(1, 0), Position(1, 1)};
    GenerateRotations(3);
    Move(0, 3);
}

TBlock::TBlock() {
    id = 6;
    cells[0] = {Position(0, 1), Position(1, 0), Position(1, 1), Position(1, 2)};
    GenerateRotations(3);
    Move(0, 3);
}

ZBlock::ZBlock() {
    id = 7;
    cells[0] = {Position(0, 0), Position(0, 1), Position(1, 1), Position(1, 2)};
    GenerateRotations(3);
    Move(0, 3);
}
