#include "colors.h"

const Color cyan      = { 24, 210, 230, 255}; // I
const Color yellow    = {242, 204,  28, 255}; // O
const Color magenta   = {188,  54, 236, 255}; // T
const Color green     = { 44, 214,  68, 255}; // S
const Color red       = {236,  46,  60, 255}; // Z
const Color blue      = { 38, 106, 242, 255}; // J
const Color orange    = {240, 124,  24, 255}; // L
const Color darkGrey  = { 14,  17,  29, 255}; // Empty cell
const Color darkGray  = darkGrey;
const Color lightBlue = { 21,  24,  40, 255}; // Dark retro panel (#151828)
const Color darkBlue  = { 13,  14,  21, 255}; // Deep dark background (#0D0E15)
const Color garbageGray = { 82,  88, 108, 255}; // Garbage rows (versus mode)

std::vector<Color> GetCellColors() {
    return {darkGrey, orange, blue, cyan, yellow, green, magenta, red, garbageGray};
}
