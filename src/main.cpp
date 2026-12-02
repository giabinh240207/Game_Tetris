#include <raylib.h>

int main()
{
    InitWindow(300, 600, "raylib Tetris");
    SetTargetFPS(60); //số khung hình trên giây

    while(WindowShouldClose()==false)
    {
        BeginDrawing();
        
        EndDrawing();
    }

    CloseWindow();
}