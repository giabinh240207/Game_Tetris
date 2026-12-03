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
constexpr Rectangle MENU_FX_TEST = {205, 475, 290, 48};
constexpr Rectangle SCORES_BACK = {205, 500, 290, 52};
constexpr Rectangle OVERLAY_RESUME = {60, 260, 90, 90};
constexpr Rectangle OVERLAY_RESTART = {175, 260, 90, 90};
constexpr Rectangle OVERLAY_SOUND = {290, 260, 90, 90};
constexpr Rectangle OVERLAY_SHAKE = {405, 260, 90, 90};
constexpr Rectangle OVERLAY_HOME = {520, 260, 90, 90};
constexpr Rectangle GAME_FX = {510, 340, 180, 38};
constexpr Rectangle PREVIEW_DROP = {340, 235, 320, 55};
constexpr Rectangle PREVIEW_AUTO = {340, 300, 320, 55};
constexpr Rectangle PREVIEW_COLOR = {340, 365, 320, 55};
constexpr Rectangle PREVIEW_MENU = {340, 430, 320, 55};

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

void DrawFittedText(Font font, const char* value, Rectangle bounds,
                    float preferredSize, Color color, float spacing = 2)
{
    float size = preferredSize;
    Vector2 measured = MeasureTextEx(font, value, size, spacing);
    while ((measured.x > bounds.width - 8 || measured.y > bounds.height - 4) && size > 12)
    {
        size -= 1;
        measured = MeasureTextEx(font, value, size, spacing);
    }
    DrawTextEx(font, value, {bounds.x + (bounds.width - measured.x) / 2,
                             bounds.y + (bounds.height - measured.y) / 2},
               size, spacing, color);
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
    DrawFittedText(font, gameOver ? "GAME OVER" : "PAUSED", {85, 184, 530, 62}, 46, WHITE);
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
        DrawFittedText(font, labels[i], {buttons[i].x - 5, 359, 100, 30},
                       21, active ? WHITE : LIGHTGRAY);
    }
    DrawFittedText(font, saveFailed ? "SCORE SAVE FAILED" :
                   gameOver ? "RETRY OR MENU" : "ESC / P / F1 TO RESUME",
                   {85, 404, 530, 37}, 23, saveFailed ? RED : WHITE);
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
    DrawFittedText(font, "HIGHSCORES", {55, 60, 590, 98}, 56, WHITE);
    const Rectangle columns[] = {{72, 174, 47, 33}, {131, 174, 154, 33},
                                 {302, 174, 121, 33}, {433, 174, 106, 33},
                                 {550, 174, 82, 33}};
    const char* headings[] = {"#", "SCORE", "MODE", "LINES", "DATE"};
    for (int col = 0; col < 5; ++col)
        DrawFittedText(font, headings[col], columns[col], 25, WHITE);
    const auto& entries = scores.Entries();
    if (entries.empty())
        DrawFittedText(font, "NO SCORES YET", {55, 270, 590, 65}, 28, LIGHTGRAY);
    for (std::size_t i = 0; i < entries.size() && i < 10; ++i)
    {
        float y = 215.0f + float(i) * 26.0f;
        Color color = i == 0 ? GOLD : WHITE;
        DrawFittedText(font, to_string(i + 1).c_str(), {72, y, 47, 25}, 23, color);
        DrawFittedText(font, to_string(entries[i].score).c_str(), {131, y, 154, 25}, 23, color);
        DrawFittedText(font, DifficultyName(static_cast<Difficulty>(entries[i].difficulty)),
                       {302, y, 121, 25}, 23, color);
        DrawFittedText(font, to_string(entries[i].lines).c_str(), {433, y, 106, 25}, 23, color);
        std::time_t time = static_cast<std::time_t>(entries[i].timestamp);
        std::tm* date = std::localtime(&time);
        char dateText[16] = "--/--";
        if (date) std::strftime(dateText, sizeof(dateText), "%d/%m", date);
        DrawFittedText(font, dateText, {550, y, 82, 25}, 23, color);
    }
    DrawButton(SCORES_BACK, darkBlue);
    DrawFittedText(font, "BACK TO MENU", {205, 503, 290, 28}, 26, WHITE);
    DrawFittedText(font, "F2 / BACKSPACE", {205, 531, 290, 18}, 16, LIGHTGRAY);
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
    DrawFittedText(font, to_string(best).c_str(), {377, 128, 109, 39}, 27, WHITE);
}

void DrawStartMenu(Font font, Difficulty selected, bool muted)
{
    ClearBackground(darkBlue);
    DrawRectangleRounded({40, 45, 620, 530}, 0.12f, 8, lightBlue);
    DrawRectangleRounded({55, 60, 590, 110}, 0.18f, 8, darkBlue);
    DrawFittedText(font, "TETRIS", {55, 60, 590, 110}, 68, WHITE);
    DrawFittedText(font, "SELECT DIFFICULTY", {70, 179, 560, 39}, 29, WHITE);
    DrawFittedText(font, "LEFT / RIGHT OR 1-3", {70, 213, 560, 34}, 23, WHITE);
    const char* names[] = {"EASY", "NORMAL", "HARD"};
    for (int i = 0; i < 3; ++i)
    {
        bool active = static_cast<int>(selected) == i;
        DrawButton(DifficultyButton(i), active ? darkBlue : Fade(darkBlue, 0.45f));
        DrawFittedText(font, names[i], DifficultyButton(i), 32,
                       active ? WHITE : LIGHTGRAY);
    }
    DrawButton(MENU_START, darkBlue);
    DrawFittedText(font, "START / ENTER", MENU_START, 32, WHITE);
    DrawButton(MENU_SOUND, darkBlue);
    DrawFittedText(font, "SOUND", {83, 414, 125, 48}, 25, WHITE);
    DrawFittedText(font, muted ? "OFF" : "ON", {208, 414, 89, 48}, 25,
                   muted ? LIGHTGRAY : GREEN);
    DrawButton(MENU_SCORES, darkBlue);
    DrawFittedText(font, "HIGHSCORES", MENU_SCORES, 26, WHITE);
    DrawButton(MENU_FX_TEST, darkBlue);
    DrawFittedText(font, "FX TEST", MENU_FX_TEST, 28, WHITE);
    DrawFittedText(font, "ESC - EXIT", {205, 531, 290, 30}, 20, WHITE);
}

void DrawFxPreviewScreen(Font font, Game& game, bool shakeEnabled, bool autoDrop)
{
    ClearBackground(darkBlue);
    Vector2 shake = shakeEnabled ? game.GetShakeOffset() : Vector2{0, 0};
    Camera2D camera = {shake, {0, 0}, 0, 1};
    BeginMode2D(camera);
    game.Draw();
    EndMode2D();
    DrawRectangleRounded({325, 20, 355, 190}, 0.12f, 8, lightBlue);
    DrawFittedText(font, "FX TEST", {340, 30, 325, 56}, 44, WHITE);
    const char* blockNames[] = {"L", "J", "I", "O", "S", "T", "Z"};
    int blockId = game.PreviewBlockId();
    DrawRectangleRounded({350, 100, 300, 50}, 0.2f, 6, darkBlue);
    DrawFittedText(font, (string("BLOCK ") + blockNames[blockId - 1] +
                          "  " + to_string(blockId) + "/7").c_str(),
                   {360, 103, 280, 42}, 29, GetCellColors()[blockId]);
    DrawFittedText(font, game.PreviewBlockHidden() ? "NEXT BLOCK SOON" : "ONE BLOCK AT A TIME",
                   {340, 163, 325, 32}, 23, WHITE);
    DrawButton(PREVIEW_DROP, lightBlue);
    DrawFittedText(font, game.PreviewBlockHidden() ? "DROPPING..." : "DROP / SPACE",
                   PREVIEW_DROP, 29, game.PreviewBlockHidden() ? LIGHTGRAY : WHITE);
    DrawButton(PREVIEW_AUTO, autoDrop ? GREEN : lightBlue);
    DrawFittedText(font, autoDrop ? "AUTO DROP: ON" : "AUTO DROP: OFF",
                   PREVIEW_AUTO, 27, WHITE);
    DrawButton(PREVIEW_COLOR, lightBlue);
    const char* tintName = game.GetLightningColorMode() == LightningColorMode::Block ? "BLOCK" :
                           game.GetLightningColorMode() == LightningColorMode::White ? "WHITE" : "GRAY";
    DrawFittedText(font, (string("FX COLOR: ") + tintName).c_str(),
                   PREVIEW_COLOR, 27, WHITE);
    DrawButton(PREVIEW_MENU, lightBlue);
    DrawFittedText(font, "BACK TO MENU", PREVIEW_MENU, 27, WHITE);
    DrawFittedText(font, "HOLD SPACE FOR REPEATED DROPS", {325, 508, 355, 37}, 19, WHITE);
    DrawFittedText(font, "F4: COLOR     ESC: MENU", {325, 543, 355, 37}, 19, LIGHTGRAY);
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
    bool fxPreview = false;
    double previewNextAt = -1.0;
    double previewAutoAt = 0.0;
    bool previewAutoDrop = false;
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
            if (clicked && CheckCollisionPointRec(mouse, MENU_FX_TEST))
            {
                game.StartPreviewMode();
                fxPreview = true;
                inMenu = false;
                previewNextAt = -1.0;
                previewAutoAt = GetTime();
                previewAutoDrop = false;
                PauseMusicStream(game.music);
                BeginDrawing();
                DrawFxPreviewScreen(font, game, shakeEnabled, previewAutoDrop);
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
        if (fxPreview)
        {
            if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_F2) ||
                (clicked && CheckCollisionPointRec(mouse, PREVIEW_MENU)))
            {
                fxPreview = false;
                inMenu = true;
                continue;
            }
            if (IsKeyPressed(KEY_F4) || (clicked && CheckCollisionPointRec(mouse, PREVIEW_COLOR)))
                game.CycleLightningColorMode();
            double now = GetTime();
            if (clicked && CheckCollisionPointRec(mouse, PREVIEW_AUTO))
            {
                previewAutoDrop = !previewAutoDrop;
                previewAutoAt = now + 0.15;
            }
            if (game.PreviewBlockHidden() && now >= previewNextAt)
            {
                game.AdvancePreviewBlock();
                previewAutoAt = now + 0.28;
            }
            bool manualDrop = IsKeyPressed(KEY_SPACE) ||
                              (clicked && CheckCollisionPointRec(mouse, PREVIEW_DROP));
            bool repeatedDrop = (previewAutoDrop || IsKeyDown(KEY_SPACE)) && now >= previewAutoAt;
            if (!game.PreviewBlockHidden() && (manualDrop || repeatedDrop))
            {
                game.HardDrop();
                previewNextAt = now + 0.45;
                previewAutoAt = previewNextAt + 0.28;
            }
            BeginDrawing();
            DrawFxPreviewScreen(font, game, shakeEnabled, previewAutoDrop);
            EndDrawing();
            continue;
        }
        bool wasPaused = game.paused;
        bool wasGameOver = game.gameOver;
        if (IsKeyPressed(KEY_F4) ||
            (clicked && !game.paused && !game.gameOver && CheckCollisionPointRec(mouse, GAME_FX)))
            game.CycleLightningColorMode();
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
        DrawRectangleRounded({510, 215, 180, 115}, 0.2f, 6, lightBlue);
        DrawRectangleRounded({320, 400, 170, 75}, 0.2f, 6, lightBlue);
        DrawButton(GAME_FX, lightBlue);
        DrawFittedText(font,"Hold",{510,10,180,45},38,WHITE);
        if (!game.HasHeldBlock())
            DrawFittedText(font,"EMPTY",{510,85,180,95},30,WHITE);
        DrawFittedText(font,"C / SHIFT",{510,219,180,32},25,WHITE);
        DrawFittedText(font,"STORE / SWAP",{510,250,180,32},23,WHITE);
        DrawFittedText(font, game.CanHoldBlock() ? "READY" : "USED - DROP FIRST",
                       {510,284,180,35}, game.CanHoldBlock() ? 28 : 19,
                       game.CanHoldBlock() ? GREEN : LIGHTGRAY);
        const char* lightningMode = game.GetLightningColorMode() == LightningColorMode::Block
                                        ? "FX BLOCK / F4" :
                                    game.GetLightningColorMode() == LightningColorMode::White
                                        ? "FX WHITE / F4" : "FX GRAY / F4";
        DrawFittedText(font, lightningMode, {510, 340, 180, 38}, 19, WHITE);

        DrawFittedText(font,"Score",{320,10,170,45},38,WHITE);

        // ve diem len o vuong 
        string scoreText = to_string(game.score);
        DrawFittedText(font, scoreText.c_str(),{320,55,170,60},38,WHITE);
        DrawHighScoreBadge(font, std::max(scores.Best(), game.score));
        DrawFittedText(font, (string(DifficultyName(game.GetDifficulty())) + "  LV " +
                       to_string(game.GetLevel())).c_str(), {320,400,170,38}, 27, WHITE);
        if (!saveFailed)
            DrawFittedText(font, ("LINES " + to_string(game.GetLinesCleared())).c_str(),
                           {320,437,170,33}, 23, WHITE);
        DrawFittedText(font,"Next",{320,172,170,45},38,WHITE);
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
