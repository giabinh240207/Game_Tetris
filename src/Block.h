#pragma once 
#include <vector>
#include<map>
#include "position.h"
#include "colors.h"

using namespace std;
class Block
{
    public:
        Block();
        void Draw();
        int id; // ma dinh danh phan biet cac khoi khac nhau 
        map<int, vector<Position>> cells;
    private:
        int cellSize;
        int rotationState;
        vector<Color> colors;
};