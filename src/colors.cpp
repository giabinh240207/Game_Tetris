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
    const Color lightBlue = {59,85,162,255} ; // mau oo diem 
    const Color darkBlue = {44,44,127,255};  // mau nen 


vector<Color> GetCellColors(){
    return {darkGrey,orange,blue,cyan,yellow,green,magenta,red};
}

