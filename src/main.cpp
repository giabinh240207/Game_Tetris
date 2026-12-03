#include <raylib.h>
#include "Game.h"
#include "colors.h"
#include<iostream>
#include<string>


using namespace std;

constexpr double INITIAL_DROP_INTERVAL = 0.7; // seconds per row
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

void DrawStartMenu(Font font)
{
    ClearBackground(darkBlue);
    DrawRectangleRounded({40, 55, 420, 510}, 0.12f, 8, lightBlue);
    DrawRectangleRounded({55, 75, 390, 130}, 0.18f, 8, darkBlue);
    DrawTextEx(font, "TETRIS", {105, 100}, 72, 2, WHITE);
    DrawTextEx(font, "ENTER - START", {117, 240}, 36, 2, WHITE);
    DrawTextEx(font, "ARROWS - MOVE / ROTATE", {92, 330}, 25, 2, WHITE);
    DrawTextEx(font, "SPACE - HARD DROP", {105, 372}, 25, 2, WHITE);
    DrawTextEx(font, "P / F1 - PAUSE", {140, 414}, 25, 2, WHITE);
    DrawTextEx(font, "C / SHIFT - HOLD", {125, 456}, 25, 2, WHITE);
    DrawTextEx(font, "ESC - EXIT", {160, 498}, 25, 2, WHITE);
}

int main()
{
    InitWindow(700, 620, "raylib Tetris");
    SetTargetFPS(60); //số khung hình trên giây
    Font font = LoadFontEx("Font/monogram.ttf",64,0,0);
    Game game = Game();
    bool inMenu = true;
    PauseMusicStream(game.music);

    while(WindowShouldClose()==false)
    {
        UpdateMusicStream(game.music);
        if (inMenu)
        {
            if (IsKeyPressed(KEY_ENTER))
            {
                inMenu = false;
                ResumeMusicStream(game.music);
                lastUpdateTime = GetTime();
            }
            BeginDrawing();
            DrawStartMenu(font);
            EndDrawing();
            continue;
        }
        bool wasPaused = game.paused;
        bool hardDropPressed = !game.paused && !game.gameOver && IsKeyPressed(KEY_SPACE);
        game.HandleInput();
        // Restart the fall interval after pause, resume, or hard drop.
        if(game.paused || wasPaused != game.paused || hardDropPressed || game.holdActivated)
            lastUpdateTime = GetTime();
        else if(EventTriggered(INITIAL_DROP_INTERVAL))
            game.MoveBlockDown();
        BeginDrawing();
        ClearBackground(darkBlue);
        // ve o nen 

        DrawRectangleRounded({320, 55, 170, 60},0.3,6,lightBlue);
        DrawRectangleRounded({320, 215, 170, 180},0.3,6,lightBlue);
        DrawRectangleRounded({510, 55, 180, 150}, 0.3, 6, lightBlue);
        DrawTextEx(font,"Hold",{555,15},38,2,WHITE);
        if (!game.HasHeldBlock())
            DrawTextEx(font,"EMPTY",{555,110},30,2,WHITE);
        DrawTextEx(font,"C / SHIFT",{525,220},25,2,WHITE);
        DrawTextEx(font,"STORE / SWAP",{523,255},23,2,WHITE);
        DrawTextEx(font, game.CanHoldBlock() ? "READY" : "USED - DROP FIRST",
                   {game.CanHoldBlock() ? 555.0f : 515.0f, 290},
                   game.CanHoldBlock() ? 28 : 19, 2,
                   game.CanHoldBlock() ? GREEN : LIGHTGRAY);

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

    UnloadFont(font);
    CloseWindow();
}
