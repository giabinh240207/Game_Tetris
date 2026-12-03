#include <raylib.h>
#include "Game.h"


double lastUpdateTime = 0; //Bien theo doi thoi gian cap nhat cuoi cung cua tro choi
bool EventTriggered(double interval) // ham kiem tra xem mot khoan thoi gian nao do da troi qua hay chua 
{
    double currentTime =  GetTime();
    if(currentTime - lastUpdateTime >= interval){
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}
int main()
{
    Color darkBlue = {44,44,127,255}; // tao mau dark blue  
    InitWindow(500, 620, "raylib Tetris");
    SetTargetFPS(60); //số khung hình trên giây
    Game game = Game();

    while(WindowShouldClose()==false)
    {

        game.HandleInput();
        if(EventTriggered(0.01))   game.MoveBlockDown(); // xoay mot khoang thoi gian thi khoi se roi xuong 
        BeginDrawing();
        ClearBackground(darkBlue);
        game.Draw();
        EndDrawing();
    }

    CloseWindow();
}