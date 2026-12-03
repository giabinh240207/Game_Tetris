#include <raylib.h>
#include "Game.h"
#include "colors.h"
#include<iostream>
#include<string>


using namespace std;

constexpr double INITIAL_DROP_INTERVAL = 0.3; // seconds per row; keep main's latest speed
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
        UpdateMusicStream(game.music);
        bool wasPaused = game.paused;
        bool hardDropPressed = !game.paused && !game.gameOver && IsKeyPressed(KEY_SPACE);
        game.HandleInput();
        // Restart the fall interval after pause, resume, or hard drop.
        if(game.paused || wasPaused != game.paused || hardDropPressed)
            lastUpdateTime = GetTime();
        else if(EventTriggered(INITIAL_DROP_INTERVAL))
            game.MoveBlockDown();
        BeginDrawing();
        ClearBackground(darkBlue);
        // ve o nen 

        DrawRectangleRounded({320, 55, 170, 60},0.3,6,lightBlue);
        DrawRectangleRounded({320, 215, 170, 180},0.3,6,lightBlue);

        DrawTextEx(font,"Score",{355,15},38,2,WHITE);

        // ve diem len o vuong 
        string scoreText = to_string(game.score);
        Vector2 textSize = MeasureTextEx(font, scoreText.c_str(), 38, 2);
        // Ô điểm số: x = 320, y = 55, rộng 170, cao 60 (thay bằng số của bạn)
        DrawTextEx(font, scoreText.c_str(),{320 + (170 - textSize.x) / 2, 65}, 38, 2, WHITE);
        // ve diem len o vuong 

        DrawTextEx(font,"Next",{370,175},38,2,WHITE);
        
        if(game.gameOver){
            DrawTextEx(font,"GAME OVER",{320,450},38,2,WHITE);
            DrawTextEx(font,"Enter to retry",{320,490},23,2,WHITE);
       }
        else if(game.paused){
            DrawTextEx(font,"PAUSED",{345,450},38,2,WHITE);
            DrawTextEx(font,"F1 / P: resume",{320,490},23,2,WHITE);
        }
        game.Draw();
        EndDrawing();
    }

    CloseWindow();
}
