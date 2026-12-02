#include <raylib.h>
#include "Grid.h"
#include "Blocks.cpp"

int main()
{
    Color darkBlue = {44,44,127,255}; // tao mau dark blue  
    InitWindow(300, 600, "raylib Tetris");
    SetTargetFPS(60); //số khung hình trên giây

    Grid grid = Grid();
    grid.Print();

    LBlock block = LBlock();
   


    while(WindowShouldClose()==false)
    {
        BeginDrawing();
        ClearBackground(darkBlue);
        grid.Draw();
        block.Draw();
        EndDrawing();
    }

    CloseWindow();
}