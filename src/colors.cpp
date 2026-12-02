#include "colors.h"

using namespace std;

    const Color cyan    = { 30, 190, 220, 255}; // I
    const Color yellow  = {240, 220,  30, 255}; // O (suy ra từ viền vàng)
    const Color magenta = {200,  50, 200, 255}; // T
    const Color green   = { 50, 200,  50, 255}; // S
    const Color red     = {240,  70,  20, 255}; // Z
    const Color blue    = { 30,  80, 230, 255}; // J
    const Color orange  = {230, 120,  20, 255}; // L
    const Color darkGrey = {26,31,40,225}; // màu cho ô trống 

vector<Color> GetCellColors(){
    return {darkGrey,orange,yellow,magenta,green,red,blue,orange};
}
