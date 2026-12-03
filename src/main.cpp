#include <raylib.h>
#include "Game.h"
#include "colors.h"
#include "ScoreStore.h"
#include<iostream>
#include<string>
#include <algorithm>
#include <ctime>


using namespace std;

constexpr Rectangle MENU_START = {205, 350, 290, 55};
constexpr Rectangle MENU_SOUND = {75, 414, 230, 48};
constexpr Rectangle MENU_SCORES = {350, 414, 270, 48};
constexpr Rectangle SCORES_BACK = {205, 500, 290, 52};
constexpr Rectangle OVERLAY_RESUME = {60, 260, 90, 90};
constexpr Rectangle OVERLAY_RESTART = {175, 260, 90, 90};
constexpr Rectangle OVERLAY_SOUND = {290, 260, 90, 90};
constexpr Rectangle OVERLAY_SHAKE = {405, 260, 90, 90};
constexpr Rectangle OVERLAY_HOME = {520, 260, 90, 90};

enum class OverlayAction { None, Resume, Restart, Sound, Shake, Home };

OverlayAction OverlayActionAt(Vector2 point)
{
    if (CheckCollisionPointRec(point, OVERLAY_RESUME)) return OverlayAction::Resume;
    if (CheckCollisionPointRec(point, OVERLAY_RESTART)) return OverlayAction::Restart;
    if (CheckCollisionPointRec(point, OVERLAY_SOUND)) return OverlayAction::Sound;
    if (CheckCollisionPointRec(point, OVERLAY_SHAKE)) return OverlayAction::Shake;
    if (CheckCollisionPointRec(point, OVERLAY_HOME)) return OverlayAction::Home;
    return OverlayAction::None;
}

Rectangle DifficultyButton(int index)
{
    return {float(77 + index * 185), 265, 170, 68};
}

Difficulty DifficultyFromClick(Vector2 point, Difficulty current)
{
    for (int i = 0; i < 3; ++i)
        if (CheckCollisionPointRec(point, DifficultyButton(i)))
            return static_cast<Difficulty>(i);
    return current;
}

void DrawButton(Rectangle rect, Color color)
{
    bool hover = CheckCollisionPointRec(GetMousePosition(), rect);
    DrawRectangleRounded(rect, 0.2f, 6, hover ? ColorBrightness(color, 0.18f) : color);
}

void DrawOverlayIcon(OverlayAction action, Vector2 center, bool enabled)
{
    Color ink = enabled ? WHITE : LIGHTGRAY;
    if (action == OverlayAction::Resume)
    {
        DrawTriangle({center.x - 10, center.y - 18},
                     {center.x - 10, center.y + 18}, {center.x + 20, center.y}, ink);
    }
    else if (action == OverlayAction::Restart)
    {
        DrawRing(center, 17, 22, 45, 330, 40, ink);
        DrawTriangle({center.x + 21, center.y - 19},
                     {center.x + 27, center.y - 2}, {center.x + 10, center.y - 5}, ink);
    }
    else if (action == OverlayAction::Sound)
    {
        DrawRectangle(int(center.x - 23), int(center.y - 9), 12, 18, ink);
        DrawTriangle({center.x - 14, center.y - 9}, {center.x - 14, center.y + 9},
                     {center.x + 2, center.y + 19}, ink);
        DrawLineEx({center.x - 14, center.y - 9}, {center.x + 2, center.y - 19}, 4, ink);
        DrawLineEx({center.x + 2, center.y - 19}, {center.x + 2, center.y + 19}, 4, ink);
        if (enabled)
        {
            DrawRing(center, 22, 25, 300, 420, 24, ink);
            DrawRing(center, 33, 36, 310, 410, 24, ink);
        }
        else DrawLineEx({center.x - 29, center.y + 27}, {center.x + 30, center.y - 27}, 5, RED);
    }
    else if (action == OverlayAction::Shake)
    {
        DrawRectangleLinesEx({center.x - 14, center.y - 22, 28, 44}, 3, ink);
        DrawLineEx({center.x - 6, center.y + 14}, {center.x + 6, center.y + 14}, 2, ink);
        if (enabled)
        {
            DrawLineEx({center.x - 26, center.y - 12}, {center.x - 22, center.y - 4}, 3, ink);
            DrawLineEx({center.x - 26, center.y + 4}, {center.x - 22, center.y + 12}, 3, ink);
            DrawLineEx({center.x + 22, center.y - 12}, {center.x + 26, center.y - 4}, 3, ink);
            DrawLineEx({center.x + 22, center.y + 4}, {center.x + 26, center.y + 12}, 3, ink);
        }
        else DrawLineEx({center.x - 27, center.y + 27}, {center.x + 27, center.y - 27}, 5, RED);
    }
    else if (action == OverlayAction::Home)
        for (int offset : {-15, 0, 15})
            DrawRectangle(int(center.x - 22), int(center.y + offset - 3), 44, 6, ink);
}

void DrawPauseOverlay(Font font, bool gameOver, bool muted, bool shakeEnabled, bool saveFailed)
{
    DrawRectangle(0, 0, 700, 620, Fade(BLACK, 0.78f));
    DrawRectangleRounded({35, 165, 630, 295}, 0.10f, 8, lightBlue);
    DrawTextEx(font, gameOver ? "GAME OVER" : "PAUSED",
               {gameOver ? 225.0f : 270.0f, 191}, 46, 2, WHITE);
    const OverlayAction actions[] = {OverlayAction::Resume, OverlayAction::Restart,
                                     OverlayAction::Sound, OverlayAction::Shake,
                                     OverlayAction::Home};
    const Rectangle buttons[] = {OVERLAY_RESUME, OVERLAY_RESTART, OVERLAY_SOUND,
                                  OVERLAY_SHAKE, OVERLAY_HOME};
    const char* labels[] = {"PLAY", "RETRY", "SOUND", "SHAKE", "MENU"};
    for (int i = 0; i < 5; ++i)
    {
        bool active = i != 0 || !gameOver;
        DrawButton(buttons[i], active ? darkBlue : Fade(darkBlue, 0.4f));
        Vector2 center = {buttons[i].x + 45, buttons[i].y + 45};
        bool iconEnabled = i == 2 ? !muted : i == 3 ? shakeEnabled : active;
        DrawOverlayIcon(actions[i], center, iconEnabled);
        DrawTextEx(font, labels[i], {buttons[i].x + (i == 1 ? 15.0f : 18.0f), 363},
                   21, 2, active ? WHITE : LIGHTGRAY);
    }
    if (saveFailed) DrawTextEx(font, "SCORE SAVE FAILED", {218, 409}, 23, 2, RED);
    else DrawTextEx(font, gameOver ? "RETRY OR MENU" : "ESC / P / F1 TO RESUME",
                    {gameOver ? 241.0f : 181.0f, 409}, 23, 2, WHITE);
}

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

const char* DifficultyName(Difficulty difficulty)
{
    const char* names[] = {"EASY", "NORMAL", "HARD"};
    return names[static_cast<int>(difficulty)];
}

void DrawHighScoresPage(Font font, const ScoreStore& scores)
{
    ClearBackground(darkBlue);
    DrawRectangleRounded({40, 45, 620, 530}, 0.12f, 8, lightBlue);
    DrawRectangleRounded({55, 60, 590, 98}, 0.18f, 8, darkBlue);
    DrawTextEx(font, "HIGHSCORES", {160, 86}, 56, 2, WHITE);
    DrawTextEx(font, "#", {83, 178}, 25, 2, WHITE);
    DrawTextEx(font, "SCORE", {155, 178}, 25, 2, WHITE);
    DrawTextEx(font, "MODE", {327, 178}, 25, 2, WHITE);
    DrawTextEx(font, "LINES", {445, 178}, 25, 2, WHITE);
    DrawTextEx(font, "DATE", {562, 178}, 25, 2, WHITE);
    const auto& entries = scores.Entries();
    if (entries.empty())
        DrawTextEx(font, "NO SCORES YET", {225, 285}, 28, 2, LIGHTGRAY);
    for (std::size_t i = 0; i < entries.size() && i < 10; ++i)
    {
        float y = 215.0f + float(i) * 26.0f;
        Color color = i == 0 ? GOLD : WHITE;
        DrawTextEx(font, to_string(i + 1).c_str(), {83, y}, 23, 2, color);
        DrawTextEx(font, to_string(entries[i].score).c_str(), {155, y}, 23, 2, color);
        DrawTextEx(font, DifficultyName(static_cast<Difficulty>(entries[i].difficulty)),
                   {327, y}, 23, 2, color);
        DrawTextEx(font, to_string(entries[i].lines).c_str(), {450, y}, 23, 2, color);
        std::time_t time = static_cast<std::time_t>(entries[i].timestamp);
        std::tm* date = std::localtime(&time);
        char dateText[16] = "--/--";
        if (date) std::strftime(dateText, sizeof(dateText), "%d/%m", date);
        DrawTextEx(font, dateText, {562, y}, 23, 2, color);
    }
    DrawButton(SCORES_BACK, darkBlue);
    DrawTextEx(font, "BACK TO MENU", {237, 511}, 30, 2, WHITE);
    DrawTextEx(font, "F2 / BACKSPACE", {230, 563}, 20, 2, WHITE);
}

void DrawHighScoreBadge(Font font, int best)
{
    DrawRectangleRounded({320, 125, 170, 45}, 0.25f, 6, lightBlue);
    DrawLineEx({331, 150}, {331, 138}, 3, GOLD);
    DrawLineEx({331, 138}, {341, 145}, 3, GOLD);
    DrawLineEx({341, 145}, {349, 132}, 3, GOLD);
    DrawLineEx({349, 132}, {358, 145}, 3, GOLD);
    DrawLineEx({358, 145}, {369, 138}, 3, GOLD);
    DrawLineEx({369, 138}, {369, 150}, 3, GOLD);
    DrawRectangle(331, 150, 38, 7, GOLD);
    DrawTextEx(font, to_string(best).c_str(), {380, 134}, 27, 2, WHITE);
}

void DrawStartMenu(Font font, Difficulty selected, bool muted)
{
    ClearBackground(darkBlue);
    DrawRectangleRounded({40, 45, 620, 530}, 0.12f, 8, lightBlue);
    DrawRectangleRounded({55, 60, 590, 110}, 0.18f, 8, darkBlue);
    DrawTextEx(font, "TETRIS", {215, 77}, 68, 2, WHITE);
    DrawTextEx(font, "SELECT DIFFICULTY", {183, 185}, 29, 2, WHITE);
    DrawTextEx(font, "LEFT / RIGHT OR 1-3", {170, 220}, 23, 2, WHITE);
    const char* names[] = {"EASY", "NORMAL", "HARD"};
    for (int i = 0; i < 3; ++i)
    {
        int x = 77 + i * 185;
        bool active = static_cast<int>(selected) == i;
        DrawButton(DifficultyButton(i), active ? darkBlue : Fade(darkBlue, 0.45f));
        DrawTextEx(font, names[i], {float(x + (i == 1 ? 23 : 38)), 280}, 32, 2,
                   active ? WHITE : LIGHTGRAY);
    }
    DrawButton(MENU_START, darkBlue);
    DrawTextEx(font, "START / ENTER", {233, 363}, 32, 2, WHITE);
    DrawButton(MENU_SOUND, darkBlue);
    DrawTextEx(font, "SOUND", {87, 425}, 25, 2, WHITE);
    DrawTextEx(font, muted ? "OFF" : "ON", {225, 425}, 25, 2, muted ? LIGHTGRAY : GREEN);
    DrawButton(MENU_SCORES, darkBlue);
    DrawTextEx(font, "HIGHSCORES", {372, 425}, 26, 2, WHITE);
    DrawTextEx(font, "ESC - EXIT", {245, 480}, 24, 2, WHITE);
}

int main()
{
    InitWindow(700, 620, "Tetris - Difficulty and High Scores (clickable)");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60); //số khung hình trên giây
    Font font = LoadFontEx("Font/monogram.ttf",64,0,0);
    Game game = Game();
    ScoreStore scores;
    bool inMenu = true;
    bool showScores = false;
    bool muted = false;
    bool shakeEnabled = true;
    bool saveFailed = false;
    Difficulty selected = Difficulty::Easy;
    PauseMusicStream(game.music);

    while(WindowShouldClose()==false)
    {
        UpdateMusicStream(game.music);
        bool clicked = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
        Vector2 mouse = GetMousePosition();
        bool soundKey = IsKeyPressed(KEY_M) || IsKeyPressed(KEY_F3);
        bool menuSoundClick = inMenu && !showScores && clicked &&
                              CheckCollisionPointRec(mouse, MENU_SOUND);
        if (soundKey || menuSoundClick)
        {
            muted = !muted;
            SetMasterVolume(muted ? 0.0f : 1.0f);
        }
        if (inMenu)
        {
            if (showScores)
            {
                if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_F2) ||
                    IsKeyPressed(KEY_BACKSPACE) ||
                    (clicked && CheckCollisionPointRec(mouse, SCORES_BACK)))
                    showScores = false;
                BeginDrawing();
                if (showScores) DrawHighScoresPage(font, scores);
                else DrawStartMenu(font, selected, muted);
                EndDrawing();
                continue;
            }
            if (IsKeyPressed(KEY_ESCAPE)) break;
            if (clicked && CheckCollisionPointRec(mouse, MENU_SCORES))
            {
                showScores = true;
                BeginDrawing();
                DrawHighScoresPage(font, scores);
                EndDrawing();
                continue;
            }
            if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))
                selected = static_cast<Difficulty>(std::max(0, static_cast<int>(selected) - 1));
            if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D))
                selected = static_cast<Difficulty>(std::min(2, static_cast<int>(selected) + 1));
            if (IsKeyPressed(KEY_ONE)) selected = Difficulty::Easy;
            if (IsKeyPressed(KEY_TWO)) selected = Difficulty::Normal;
            if (IsKeyPressed(KEY_THREE)) selected = Difficulty::Hard;
            if (clicked) selected = DifficultyFromClick(mouse, selected);
            if (IsKeyPressed(KEY_ENTER) ||
                (clicked && CheckCollisionPointRec(mouse, MENU_START)))
            {
                game.StartNewGame(selected);
                inMenu = false;
                saveFailed = false;
                ResumeMusicStream(game.music);
                lastUpdateTime = GetTime();
            }
            BeginDrawing();
            DrawStartMenu(font, selected, muted);
            EndDrawing();
            continue;
        }
        bool wasPaused = game.paused;
        bool wasGameOver = game.gameOver;
        if (game.gameOver && IsKeyPressed(KEY_ESCAPE))
        {
            inMenu = true;
            PauseMusicStream(game.music);
            continue;
        }
        if (!game.gameOver && (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P) ||
                               IsKeyPressed(KEY_F1)))
            game.TogglePause();
        OverlayAction action = clicked && (game.paused || game.gameOver)
                                   ? OverlayActionAt(mouse) : OverlayAction::None;
        if (action == OverlayAction::Sound)
        {
            muted = !muted;
            SetMasterVolume(muted ? 0.0f : 1.0f);
        }
        else if (action == OverlayAction::Shake) shakeEnabled = !shakeEnabled;
        else if (action == OverlayAction::Home || IsKeyPressed(KEY_F2))
        {
            inMenu = true;
            PauseMusicStream(game.music);
            continue;
        }
        else if (action == OverlayAction::Restart)
        {
            game.StartNewGame(game.GetDifficulty());
            ResumeMusicStream(game.music);
            saveFailed = false;
        }
        else if (action == OverlayAction::Resume && game.paused) game.TogglePause();
        bool hardDropPressed = !game.paused && !game.gameOver && IsKeyPressed(KEY_SPACE);
        game.HandleInput();
        // Restart the fall interval after pause, resume, or hard drop.
        if(game.paused || game.gameOver || wasPaused != game.paused ||
           hardDropPressed || game.holdActivated ||
           (wasGameOver && !game.gameOver))
            lastUpdateTime = GetTime();
        else if(EventTriggered(game.GetDropInterval()))
            game.MoveBlockDown();
        if (!wasGameOver && game.gameOver && game.score > 0)
            saveFailed = !scores.Add(game.score, game.GetLinesCleared(),
                                     static_cast<int>(game.GetDifficulty()));
        BeginDrawing();
        ClearBackground(darkBlue);
        Vector2 shake = shakeEnabled && !game.paused && !game.gameOver
                            ? game.GetShakeOffset() : Vector2{0, 0};
        Camera2D camera = {shake, {0, 0}, 0, 1};
        BeginMode2D(camera);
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
        DrawHighScoreBadge(font, std::max(scores.Best(), game.score));
        DrawTextEx(font, (string(DifficultyName(game.GetDifficulty())) + "  LV " +
                   to_string(game.GetLevel())).c_str(), {325, 405}, 27, 2, WHITE);
        if (!saveFailed)
            DrawTextEx(font, ("LINES " + to_string(game.GetLinesCleared())).c_str(),
                       {325, 435}, 23, 2, WHITE);
        DrawTextEx(font,"Next",{370,175},38,2,WHITE);
        game.Draw();
        EndMode2D();
        if (game.paused || game.gameOver)
            DrawPauseOverlay(font, game.gameOver, muted, shakeEnabled, saveFailed);
        EndDrawing();
    }

    UnloadFont(font);
    CloseWindow();
    return 0;
}
