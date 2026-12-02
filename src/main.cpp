#include <raylib.h>
#include "Game.h"

int main()
{
    Color darkBlue = {44,44,127,255}; // tao mau dark blue  
    InitWindow(300, 600, "raylib Tetris");
    SetTargetFPS(60); //số khung hình trên giây
    Game game = Game();

    while(WindowShouldClose()==false)
    {

        game.HandleInput();
        game.MoveBlockDown();
        BeginDrawing();
        ClearBackground(darkBlue);
        game.Draw();
        EndDrawing();
    }

    CloseWindow();
}