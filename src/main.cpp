#include <raylib.h>
#include "Game.h"
#include "colors.h"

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
    InitWindow(500, 620, "raylib Tetris");
    SetTargetFPS(60); //số khung hình trên giây
    Font font = LoadFontEx("Font/monogram.ttf",64,0,0);
    Game game = Game();

    while(WindowShouldClose()==false)
    {

        game.HandleInput();
        if(EventTriggered(0.1))   game.MoveBlockDown(); // xoay mot khoang thoi gian thi khoi se roi xuong 
        BeginDrawing();
        ClearBackground(darkBlue);
        DrawTextEx(font,"Score",{355,15},38,2,WHITE);
        DrawTextEx(font,"Next",{370,175},38,2,WHITE);
        DrawRectangleRounded({320, 55, 170, 60},0.3,6,lightBlue);
        game.Draw();
        EndDrawing();
    }

    CloseWindow();
}