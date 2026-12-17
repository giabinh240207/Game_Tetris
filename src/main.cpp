#include <raylib.h>
#include "Game.h"
#include "colors.h"
#include "ScoreStore.h"
#include "PlayerProfile.h"
#include<iostream>
#include<string>
#include <algorithm>
#include <ctime>
#include <cmath>


using namespace std;

constexpr Rectangle MENU_START = {205, 344, 290, 50};
constexpr Rectangle MENU_SETTINGS = {75, 407, 270, 45};
constexpr Rectangle MENU_SCORES = {350, 407, 270, 45};
constexpr Rectangle MENU_TUTORIAL = {75, 466, 270, 45};
constexpr Rectangle MENU_FX_TEST = {350, 466, 270, 45};
constexpr Rectangle MENU_NAME = {75, 160, 400, 48};
constexpr Rectangle MENU_NAME_SAVE = {490, 160, 130, 48};
constexpr Rectangle SCORES_BACK = {205, 540, 290, 48};
constexpr Rectangle SETTINGS_BACK = {205, 574, 290, 40};

Rectangle SettingsKeyButton(int index) { return {355, float(136 + index * 38), 255, 34}; }
Rectangle SettingsOptionButton(int index) { return {float(75 + index * 190), 454, 170, 45}; }
Rectangle ScoreFilterButton(int index) { return {float(65 + index * 145), 174, 135, 38}; }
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
constexpr Rectangle TUTORIAL_BACK = {350, 548, 320, 48};
Rectangle TutorialChoice(int index) { return {float(337 + (index % 2) * 166), float(133 + (index / 2) * 49), 158, 42}; }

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
    return {float(77 + index * 185), 274, 170, 56};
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

namespace MenuArt {
constexpr Color ink{27, 26, 86, 255};
constexpr Color mint{139, 246, 202, 255};
constexpr Color gold{255, 220, 105, 255};
constexpr Color sky{112, 206, 255, 255};
constexpr Color coral{255, 131, 130, 255};
constexpr Color aqua{66, 243, 214, 255};
constexpr Color teal{6, 72, 83, 255};

// Three strips leave stepped corners inside the original hit box.
void Face(Rectangle r, Color color)
{
    DrawRectangleRec({r.x + 4, r.y, r.width - 8, r.height}, color);
    DrawRectangleRec({r.x + 2, r.y + 2, r.width - 4, r.height - 4}, color);
    DrawRectangleRec({r.x, r.y + 4, r.width, r.height - 8}, color);
}

void Button(Rectangle r, Color fill, Color border = ink)
{
    const bool hover = CheckCollisionPointRec(GetMousePosition(), r);
    Face(r, ink);
    r.height -= 3;
    Face(r, border);
    const float edge = 2;
    Face({r.x + edge, r.y + edge, r.width - 2 * edge, r.height - 2 * edge},
         hover ? ColorBrightness(fill, 0.13f) : fill);
}

void Tiles(int x)
{
    DrawRectangle(x, 59, 15, 15, Color{229, 99, 227, 255});
    DrawRectangle(x + 19, 59, 15, 15, gold);
    DrawRectangle(x, 78, 15, 15, aqua);
    DrawRectangle(x + 19, 78, 15, 15, sky);
}

void Icon(int kind, int x, int y)
{
    static constexpr Color colors[] = {mint, gold, sky, coral};
    static constexpr const char* pixels[][11] = {
        {"....###....", ".##.###.##.", ".#########.", "..##...##..",
         "###.....###", "###.....###", "###.....###", "..##...##..",
         ".#########.", ".##.###.##.", "....###...."},
        {".....#.....", "....#.#....", "#...#.#...#", "##.#...#.##",
         "#.#.....#.#", "#.........#", "#.........#", "#.........#",
         "###########", "###########", "..........."},
        {"...........", "####...####", "#...###...#", "#....#....#",
         "#....#....#", "#....#....#", "#....#....#", "#....#....#",
         "#....#....#", "####.#.####", "....###...."},
        {".....####..", "....####...", "...####....", "..####.....",
         ".#########.", ".########..", ".....###...", "....###....",
         "...###.....", "..##.......", ".#........."}
    };
    for (int row = 0; row < 11; ++row)
        for (int col = 0; col < 11; ++col)
            if (pixels[kind][row][col] == '#')
                DrawRectangle(x + 3 * col - 16, y + 3 * row - 16, 3, 3, colors[kind]);
}
} // namespace MenuArt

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

void DrawMatchStats(Font font, const Game& game)
{
    const auto& s = game.GetStatistics();
    const int seconds = static_cast<int>(s.GetElapsedSeconds());
    DrawRectangle(0, 0, 700, 620, Fade(BLACK, 0.78f));
    DrawRectangleRounded({35, 165, 630, 295}, 0.10f, 8, lightBlue);
    DrawFittedText(font, "MATCH STATS", {85, 178, 530, 42}, 34, WHITE);

    auto row = [&](int i, const char* label, int value) {
        const float x = i < 6 ? 56 : 356;
        const float y = 228 + (i % 6) * 29;
        DrawFittedText(font, label, {x, y, 174, 27}, 19, WHITE);
        DrawFittedText(font, to_string(value).c_str(), {x + 174, y, 102, 27}, 19, WHITE);
    };
    row(0, "SCORE", game.score);
    row(1, "LEVEL", game.GetLevel());
    row(2, "LINES", game.GetLinesCleared());
    row(3, "PIECES", s.GetPiecesPlaced());
    row(4, "MAX COMBO", s.GetMaxCombo());
    row(5, "T-SPINS", s.GetTSpinCount());
    row(6, "SINGLE", s.GetSingleClears());
    row(7, "DOUBLE", s.GetDoubleClears());
    row(8, "TRIPLE", s.GetTripleClears());
    row(9, "TETRIS", s.GetTetrisClears());
    row(10, "PERFECT CLEAR", s.GetPerfectClears());
    DrawFittedText(font, TextFormat("TIME %02d:%02d   PPS %.2f", seconds / 60,
                   seconds % 60, s.GetPPS(s.GetElapsedSeconds())), {356, 373, 276, 27}, 18, WHITE);
    DrawFittedText(font, "RELEASE TAB TO RETURN", {85, 404, 530, 37}, 21, WHITE);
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
                   gameOver ? "RETRY OR MENU  /  HOLD TAB FOR STATS" : "ESC / P / F1 TO RESUME",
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

void DrawHighScoresPage(Font font, const ScoreStore& scores, int filter)
{
    ClearBackground(darkBlue);
    DrawRectangleRounded({40, 45, 620, 530}, 0.12f, 8, lightBlue);
    DrawRectangleRounded({55, 60, 590, 98}, 0.18f, 8, darkBlue);
    DrawFittedText(font, "HIGHSCORES", {55, 60, 590, 98}, 56, WHITE);
    const char* filters[] = {"ALL", "EASY", "NORMAL", "HARD"};
    for (int index = 0; index < 4; ++index) {
        DrawButton(ScoreFilterButton(index), index == filter + 1 ? darkBlue : Fade(darkBlue, 0.5f));
        DrawFittedText(font, filters[index], ScoreFilterButton(index), 22, WHITE);
    }
    const Rectangle columns[] = {{68, 219, 37, 30}, {110, 219, 145, 30},
                                 {263, 219, 108, 30}, {379, 219, 91, 30},
                                 {480, 219, 75, 30}, {561, 219, 76, 30}};
    const char* headings[] = {"#", "NAME", "SCORE", "MODE", "LINES", "DATE"};
    for (int col = 0; col < 6; ++col)
        DrawFittedText(font, headings[col], columns[col], 25, WHITE);
    const auto entries = scores.Top(filter);
    if (entries.empty())
        DrawFittedText(font, "NO SCORES YET", {55, 270, 590, 65}, 28, LIGHTGRAY);
    for (std::size_t i = 0; i < entries.size() && i < 10; ++i)
    {
        float y = 256.0f + float(i) * 26.0f;
        Color color = i == 0 ? GOLD : WHITE;
        DrawFittedText(font, to_string(i + 1).c_str(), {68, y, 37, 25}, 23, color);
        DrawFittedText(font, entries[i].name.c_str(), {110, y, 145, 25}, 22, color);
        DrawFittedText(font, to_string(entries[i].score).c_str(), {263, y, 108, 25}, 23, color);
        DrawFittedText(font, DifficultyName(static_cast<Difficulty>(entries[i].difficulty)),
                       {379, y, 91, 25}, 20, color);
        DrawFittedText(font, to_string(entries[i].lines).c_str(), {480, y, 75, 25}, 23, color);
        std::time_t time = static_cast<std::time_t>(entries[i].timestamp);
        std::tm* date = std::localtime(&time);
        char dateText[16] = "--/--";
        if (date) std::strftime(dateText, sizeof(dateText), "%d/%m", date);
        DrawFittedText(font, dateText, {561, y, 76, 25}, 21, color);
    }
    DrawButton(SCORES_BACK, darkBlue);
    DrawFittedText(font, "BACK TO MENU", SCORES_BACK, 25, WHITE);
}

void DrawSettingsPage(Font font, const Settings& settings, int capturing, const string& message)
{
    ClearBackground(darkBlue);
    DrawRectangleRounded({40, 25, 620, 590}, 0.09f, 8, lightBlue);
    DrawFittedText(font, "SETTINGS", {55, 35, 590, 63}, 48, WHITE);
    DrawFittedText(font, "CLICK A KEY, THEN PRESS A NEW KEY", {65, 96, 570, 34}, 21, WHITE);
    for (int i = 0; i < static_cast<int>(Action::Count); ++i) {
        Rectangle row = SettingsKeyButton(i);
        DrawFittedText(font, Settings::ActionName(static_cast<Action>(i)), {85, row.y, 260, row.height}, 24, WHITE);
        DrawButton(row, capturing == i ? GREEN : darkBlue);
        DrawFittedText(font, capturing == i ? "PRESS KEY..." : Settings::KeyName(settings.keys[i]).c_str(), row, 23, WHITE);
    }
    const char* names[] = {"MUSIC", "SFX", "SHAKE"};
    bool values[] = {settings.music, settings.effects, settings.shake};
    for (int i = 0; i < 3; ++i) {
        auto rect = SettingsOptionButton(i);
        DrawButton(rect, darkBlue);
        DrawFittedText(font, (string(names[i]) + (values[i] ? " ON" : " OFF")).c_str(), rect, 22, values[i] ? WHITE : LIGHTGRAY);
    }
    DrawButton({170, 518, 175, 35}, darkBlue);
    DrawFittedText(font, (string("TRACK ") + (settings.track == 0 ? "CRAZY" : "OVERWORLD")).c_str(), {170, 518, 175, 35}, 20, WHITE);
    DrawButton({355, 518, 175, 35}, darkBlue);
    DrawFittedText(font, "RESET KEYS", {355, 518, 175, 35}, 20, WHITE);
    DrawFittedText(font, message.c_str(), {75, 551, 550, 22}, 17, WHITE);
    DrawButton(SETTINGS_BACK, darkBlue);
    DrawFittedText(font, "BACK / ESC", SETTINGS_BACK, 23, WHITE);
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

void DrawStartMenu(Font font, Difficulty selected, const string& profileName,
                   const string& draftName, bool editingName, const string& nameMessage)
{
    ClearBackground(darkBlue);
    DrawRectangleRounded({40, 20, 620, 555}, 0.12f, 8, lightBlue);
    DrawRectangleRounded({55, 30, 590, 94}, 0.18f, 8, darkBlue);
    MenuArt::Tiles(162);
    MenuArt::Tiles(504);
    DrawFittedText(font, "TETRIS", {58, 33, 590, 94}, 64, MenuArt::teal);
    DrawFittedText(font, "TETRIS", {55, 30, 590, 94}, 64, WHITE);
    DrawFittedText(font, "TETRIS", {56, 30, 590, 94}, 64, WHITE);
    DrawFittedText(font, "PLAYER NAME - CLICK TO EDIT", {75, 127, 545, 30}, 22, WHITE);
    MenuArt::Button(MENU_NAME, darkBlue, editingName ? MenuArt::aqua : MenuArt::ink);
    const string shown = editingName ? draftName : profileName;
    if (shown.empty())
        DrawFittedText(font, "EX: BINH", MENU_NAME, 25, LIGHTGRAY);
    else
        DrawFittedText(font, shown.c_str(), MENU_NAME, 29, WHITE);
    if (editingName && int(GetTime() * 2) % 2 == 0)
    {
        float textWidth = shown.empty() ? 0 : MeasureTextEx(font, shown.c_str(), 29, 2).x;
        float caretX = shown.empty() ? MENU_NAME.x + 20 :
                       MENU_NAME.x + (MENU_NAME.width - textWidth) / 2 + textWidth + 3;
        DrawRectangle(int(std::min(caretX, MENU_NAME.x + MENU_NAME.width - 18)), 169, 3, 29, WHITE);
    }
    MenuArt::Button(MENU_NAME_SAVE, MenuArt::mint);
    DrawFittedText(font, "SAVE", MENU_NAME_SAVE, 25, MenuArt::ink);
    DrawFittedText(font, nameMessage.empty() ? (profileName.empty() ? "SET NAME BEFORE PLAY" :
                    ("PROFILE: " + profileName).c_str()) : nameMessage.c_str(),
                   {75, 210, 545, 28}, 18, WHITE);
    DrawFittedText(font, "SELECT DIFFICULTY", {70, 235, 560, 34}, 27, WHITE);
    const char* names[] = {"EASY", "NORMAL", "HARD"};
    for (int i = 0; i < 3; ++i)
    {
        bool active = static_cast<int>(selected) == i;
        constexpr Color accents[] = {MenuArt::mint, MenuArt::gold, MenuArt::coral};
        Rectangle r = DifficultyButton(i);
        MenuArt::Button(r, active ? accents[i] : darkBlue);
        if (active) {
            const float x = r.x + r.width - 34;
            DrawLineEx({x, r.y + 27}, {x + 6, r.y + 33}, 4, MenuArt::ink);
            DrawLineEx({x + 5, r.y + 33}, {x + 18, r.y + 20}, 4, MenuArt::ink);
            r.width -= 28;
        }
        DrawFittedText(font, names[i], r, 32, active ? MenuArt::ink : WHITE);
    }
    const bool ready = !profileName.empty() && !editingName;
    MenuArt::Button(MENU_START, ready ? MenuArt::teal : darkBlue,
                    ready ? MenuArt::aqua : MenuArt::ink);
    if (ready) {
        DrawTriangle({244, 358}, {244, 378}, {259, 368}, WHITE);
        DrawFittedText(font, "START / ENTER", {263, 344, 207, 48}, 29, WHITE);
    } else {
        DrawFittedText(font, "SAVE NAME FIRST", MENU_START, 29, LIGHTGRAY);
    }

    const Rectangle actions[] = {MENU_SETTINGS, MENU_SCORES, MENU_TUTORIAL, MENU_FX_TEST};
    const char* labels[] = {"SETTINGS", "HIGHSCORES", "HOW TO PLAY", "FX TEST"};
    for (int i = 0; i < 4; ++i) {
        const Rectangle r = actions[i];
        MenuArt::Button(r, darkBlue);
        MenuArt::Icon(i, int(r.x) + 36, int(r.y) + 21);
        DrawFittedText(font, labels[i], {r.x + 61, r.y, r.width - 69, r.height - 3}, 25, WHITE);
    }
    DrawFittedText(font, "ESC - EXIT", {205, 523, 290, 30}, 20, WHITE);
}

void DrawTutorialScreen(Font font, Game& game, const Settings& settings,
                        int lesson, int step, double progress)
{
    ClearBackground(darkBlue);
    DrawRectangleRounded({325, 15, 360, 590}, 0.10f, 8, lightBlue);
    Vector2 shake = settings.shake ? game.GetShakeOffset() : Vector2{0, 0};
    Camera2D camera = {shake, {0, 0}, 0, 1};
    BeginMode2D(camera);
    game.Draw();
    EndMode2D();
    DrawFittedText(font, "HOW TO PLAY", {335, 27, 340, 52}, 42, WHITE);
    DrawFittedText(font, "WATCH THE GAME PLAY", {335, 80, 340, 34}, 21, WHITE);
    const char* names[] = {"CONTROLS", "T-SPIN", "COMBO", "BACK-TO-BACK"};
    for (int i = 0; i < 4; ++i) {
        Rectangle button = TutorialChoice(i);
        DrawButton(button, i == lesson ? darkBlue : Fade(darkBlue, 0.55f));
        DrawFittedText(font, names[i], button, 21, WHITE);
    }
    const char* instructions[][3] = {
        {"MOVE, ROTATE, HOLD", "THEN HARD DROP", "ALL KEYS CAN BE CHANGED"},
        {"ROTATE T INTO A SLOT", "3 CORNERS MUST BE BLOCKED", "T-SPIN SINGLE: +800"},
        {"CLEAR LINES WITH", "CONSECUTIVE PIECES", "2ND CLEAR: +50 BONUS"},
        {"CLEAR 4 LINES TWICE", "WITHOUT A NORMAL CLEAR", "2ND TETRIS: +50%"}
    };
    for (int line = 0; line < 3; ++line)
        DrawFittedText(font, instructions[lesson][line],
                       {337, float(238 + line * 30), 336, 28}, 23, WHITE);
    string sequence = lesson == 0 ?
        Settings::KeyName(settings.keys[static_cast<int>(Action::Left)]) + " > " +
        Settings::KeyName(settings.keys[static_cast<int>(Action::RotateLeft)]) + " > " +
        Settings::KeyName(settings.keys[static_cast<int>(Action::Rotate)]) + " > " +
        Settings::KeyName(settings.keys[static_cast<int>(Action::Hold)]) + " > " +
        Settings::KeyName(settings.keys[static_cast<int>(Action::Drop)]) :
        lesson == 1 ?
        Settings::KeyName(settings.keys[static_cast<int>(Action::Rotate)]) + " > " +
        Settings::KeyName(settings.keys[static_cast<int>(Action::Drop)]) :
        Settings::KeyName(settings.keys[static_cast<int>(Action::Drop)]) + " > " +
        Settings::KeyName(settings.keys[static_cast<int>(Action::Drop)]);
    DrawFittedText(font, sequence.c_str(), {340, 326, 330, 27}, 19, GOLD);
    string action;
    if (lesson == 0) {
        const char* labels[] = {"MOVE LEFT", "ROTATE LEFT", "ROTATE RIGHT", "HOLD", "HARD DROP"};
        const Action keys[] = {Action::Left, Action::RotateLeft, Action::Rotate, Action::Hold, Action::Drop};
        int shown = std::min(step, 4);
        action = string(labels[shown]) + " / " + Settings::KeyName(settings.keys[static_cast<int>(keys[shown])]);
    } else if (lesson == 1)
        action = step == 0 ? "ROTATE / " + Settings::KeyName(settings.keys[static_cast<int>(Action::Rotate)]) :
                             "DROP / " + Settings::KeyName(settings.keys[static_cast<int>(Action::Drop)]);
    else action = "DROP / " + Settings::KeyName(settings.keys[static_cast<int>(Action::Drop)]);
    DrawRectangleRounded({340, 356, 330, 51}, 0.18f, 6, darkBlue);
    DrawFittedText(font, action.c_str(), {345, 360, 320, 43}, 23, WHITE);
    DrawFittedText(font, ("DEMO SCORE  " + to_string(game.score)).c_str(),
                   {340, 412, 330, 39}, 25, GOLD);
    DrawFittedText(font, "AUTO REPLAY - NO SCORE SAVED", {340, 496, 330, 30}, 19, WHITE);
    DrawRectangle(350, 533, 320, 5, Fade(WHITE, 0.25f));
    DrawRectangle(350, 533, int(320 * std::clamp(progress, 0.0, 1.0)), 5, GOLD);
    DrawButton(TUTORIAL_BACK, darkBlue);
    DrawFittedText(font, "BACK / ESC", TUTORIAL_BACK, 25, WHITE);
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
    DrawFittedText(font, game.PreviewBlockHidden() ? "DROPPING..." :
                   (string("DROP / ") + Settings::KeyName(game.settings.keys[static_cast<int>(Action::Drop)])).c_str(),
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
    DrawFittedText(font, (string("HOLD ") + Settings::KeyName(game.settings.keys[static_cast<int>(Action::Drop)]) +
                          " FOR REPEATED DROPS").c_str(), {325, 508, 355, 37}, 19, WHITE);
    DrawFittedText(font, "F4: COLOR     ESC: MENU", {325, 543, 355, 37}, 19, LIGHTGRAY);
}

int main()
{
    InitWindow(700, 620, "Tetris - Player Settings");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60); //số khung hình trên giây
    Font font = LoadFontEx("Font/monogram.ttf",64,0,0);
    Game game = Game();
    ScoreStore scores;
    bool inMenu = true;
    bool showScores = false;
    bool showTutorial = false;
    int tutorialLesson = 0;
    int tutorialStep = 0;
    double tutorialStartedAt = 0.0;
    bool fxPreview = false;
    double previewNextAt = -1.0;
    double previewAutoAt = 0.0;
    bool previewAutoDrop = false;
    Settings settings = Settings::Load();
    game.SetSettings(settings);
    game.SetMusicTrack(settings.track);
    bool showSettings = false;
    int capturing = -1;
    string settingsMessage;
    int scoreFilter = -1;
    string profileName = PlayerProfile::Load();
    string nameDraft;
    string nameMessage;
    bool editingName = false;
    bool escapeReturnedToMenu = false;
    bool saveFailed = false;
    Difficulty selected = Difficulty::Easy;
    PauseMusicStream(game.music);
    game.OpenMenu();

    while(WindowShouldClose()==false)
    {
        UpdateMusicStream(game.music);
        if (!IsKeyDown(KEY_ESCAPE)) escapeReturnedToMenu = false;
        bool clicked = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
        Vector2 mouse = GetMousePosition();
        if (clicked) game.Click();
        if (inMenu)
        {
            if (showTutorial)
            {
                if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_F2) ||
                    (clicked && CheckCollisionPointRec(mouse, TUTORIAL_BACK))) {
                    showTutorial = false;
                    escapeReturnedToMenu = IsKeyDown(KEY_ESCAPE);
                    game.OpenMenu();
                    BeginDrawing();
                    DrawStartMenu(font, selected, profileName, nameDraft, editingName, nameMessage);
                    EndDrawing();
                    continue;
                }
                for (int i = 0; i < 4; ++i)
                    if (clicked && CheckCollisionPointRec(mouse, TutorialChoice(i))) {
                        tutorialLesson = i;
                        tutorialStep = 0;
                        tutorialStartedAt = GetTime();
                        game.PrepareTutorial(i);
                    }
                double elapsed = GetTime() - tutorialStartedAt;
                double length = tutorialLesson == 0 ? 5.4 : tutorialLesson == 1 ? 4.3 : 5.3;
                if (elapsed >= length) {
                    tutorialStep = 0;
                    tutorialStartedAt = GetTime();
                    game.PrepareTutorial(tutorialLesson);
                    elapsed = 0.0;
                }
                const double controls[] = {0.7, 1.4, 2.1, 2.8, 3.6};
                const double spin[] = {1.0, 1.9};
                const double chain[] = {1.0, 2.4, 3.4};
                const double* times = tutorialLesson == 0 ? controls : tutorialLesson == 1 ? spin : chain;
                int count = tutorialLesson == 0 ? 5 : tutorialLesson == 1 ? 2 : 3;
                if (tutorialStep < count && elapsed >= times[tutorialStep]) {
                    if (tutorialLesson == 0) {
                        if (tutorialStep == 0) game.MoveBlockLeft();
                        if (tutorialStep == 1) game.RotateBlock(false);
                        if (tutorialStep == 2) game.RotateBlock(true);
                        if (tutorialStep == 3) game.HoldBlock();
                        if (tutorialStep == 4) game.HardDrop();
                    } else if (tutorialLesson == 1) {
                        if (tutorialStep == 0) game.RotateBlock(true);
                        if (tutorialStep == 1) game.HardDrop();
                    } else {
                        if (tutorialStep == 1) game.PrepareTutorial(tutorialLesson, true);
                        else game.HardDrop();
                    }
                    ++tutorialStep;
                }
                BeginDrawing();
                DrawTutorialScreen(font, game, settings, tutorialLesson, tutorialStep, elapsed / length);
                EndDrawing();
                continue;
            }
            if (showSettings)
            {
                if (IsKeyPressed(KEY_ESCAPE)) {
                    capturing = -1;
                    showSettings = false;
                    escapeReturnedToMenu = true;
                    game.OpenMenu();
                    BeginDrawing();
                    DrawStartMenu(font, selected, profileName, nameDraft, editingName, nameMessage);
                    EndDrawing();
                    continue;
                }
                if (capturing >= 0) {
                    int key = GetKeyPressed();
                    if (key != 0) {
                        if (settings.Bind(static_cast<Action>(capturing), key)) {
                            game.SetSettings(settings); settings.Save(); settingsMessage = "KEY SAVED";
                        } else settingsMessage = "KEY RESERVED OR ALREADY USED";
                        capturing = -1;
                    }
                } else {
                    if (clicked && CheckCollisionPointRec(mouse, SETTINGS_BACK))
                    { showSettings = false; game.OpenMenu(); }
                    else if (clicked) {
                        for (int i = 0; i < static_cast<int>(Action::Count); ++i)
                            if (CheckCollisionPointRec(mouse, SettingsKeyButton(i))) { capturing = i; settingsMessage.clear(); }
                        for (int i = 0; i < 3; ++i)
                            if (CheckCollisionPointRec(mouse, SettingsOptionButton(i))) {
                                if (i == 0) settings.music = !settings.music;
                                if (i == 1) settings.effects = !settings.effects;
                                if (i == 2) settings.shake = !settings.shake;
                                game.SetSettings(settings); settings.Save();
                            }
                        if (CheckCollisionPointRec(mouse, {170, 518, 175, 35})) {
                            settings.track = 1 - settings.track; game.SetMusicTrack(settings.track); settings.Save();
                        }
                        if (CheckCollisionPointRec(mouse, {355, 518, 175, 35})) {
                            auto defaults = Settings{}; settings.keys = defaults.keys;
                            game.SetSettings(settings); settings.Save(); settingsMessage = "DEFAULT KEYS RESTORED";
                        }
                    }
                }
                BeginDrawing();
                if (showSettings) DrawSettingsPage(font, settings, capturing, settingsMessage);
                else DrawStartMenu(font, selected, profileName, nameDraft, editingName, nameMessage);
                EndDrawing();
                continue;
            }
            if (showScores)
            {
                for (int i = 0; i < 4; ++i)
                    if (clicked && CheckCollisionPointRec(mouse, ScoreFilterButton(i))) scoreFilter = i - 1;
                if (IsKeyPressed(KEY_ONE)) scoreFilter = 0;
                if (IsKeyPressed(KEY_TWO)) scoreFilter = 1;
                if (IsKeyPressed(KEY_THREE)) scoreFilter = 2;
                if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_F2) ||
                    IsKeyPressed(KEY_BACKSPACE) ||
                    (clicked && CheckCollisionPointRec(mouse, SCORES_BACK)))
                { showScores = false; escapeReturnedToMenu = IsKeyDown(KEY_ESCAPE); game.OpenMenu(); }
                BeginDrawing();
                if (showScores) DrawHighScoresPage(font, scores, scoreFilter);
                else DrawStartMenu(font, selected, profileName, nameDraft, editingName, nameMessage);
                EndDrawing();
                continue;
            }
            if (clicked && CheckCollisionPointRec(mouse, MENU_NAME))
            {
                editingName = true;
                nameDraft.clear();
                nameMessage.clear();
            }
            if (editingName)
            {
                int character = GetCharPressed();
                while (character != 0)
                {
                    if (nameDraft.size() < 12 && ((character >= 'A' && character <= 'Z') ||
                        (character >= 'a' && character <= 'z') ||
                        (character >= '0' && character <= '9') ||
                        character == '_' || character == '-'))
                        nameDraft += char(character);
                    character = GetCharPressed();
                }
                if (IsKeyPressed(KEY_BACKSPACE) && !nameDraft.empty()) nameDraft.pop_back();
                if (IsKeyPressed(KEY_ESCAPE))
                {
                    editingName = false;
                    nameDraft.clear();
                    BeginDrawing();
                    DrawStartMenu(font, selected, profileName, nameDraft, editingName, nameMessage);
                    EndDrawing();
                    continue;
                }
            }
            if ((IsKeyPressed(KEY_ENTER) && editingName) ||
                (clicked && CheckCollisionPointRec(mouse, MENU_NAME_SAVE)))
            {
                if (editingName && !nameDraft.empty() && PlayerProfile::Save(nameDraft))
                {
                    profileName = PlayerProfile::Normalize(nameDraft);
                    editingName = false;
                    nameDraft.clear();
                    nameMessage = "PROFILE SAVED: " + profileName;
                }
                else if (editingName) nameMessage = nameDraft.empty() ? "ENTER A NAME FIRST" : "CANNOT SAVE NAME";
                else nameMessage = profileName.empty() ? "CLICK THE NAME FIELD" : "PROFILE: " + profileName;
                BeginDrawing(); DrawStartMenu(font, selected, profileName, nameDraft, editingName, nameMessage); EndDrawing();
                continue;
            }
            if (editingName)
            {
                BeginDrawing(); DrawStartMenu(font, selected, profileName, nameDraft, editingName, nameMessage); EndDrawing();
                continue;
            }
            if (IsKeyPressed(KEY_ESCAPE) && !escapeReturnedToMenu) break;
            if (clicked && CheckCollisionPointRec(mouse, MENU_SETTINGS)) {
                showSettings = true;
                game.OpenMenu();
                BeginDrawing(); DrawSettingsPage(font, settings, capturing, settingsMessage); EndDrawing();
                continue;
            }
            if (clicked && CheckCollisionPointRec(mouse, MENU_SCORES))
            {
                showScores = true;
                game.OpenMenu();
                BeginDrawing();
                DrawHighScoresPage(font, scores, scoreFilter);
                EndDrawing();
                continue;
            }
            if (clicked && CheckCollisionPointRec(mouse, MENU_TUTORIAL))
            {
                showTutorial = true;
                tutorialLesson = 0;
                tutorialStep = 0;
                tutorialStartedAt = GetTime();
                game.PrepareTutorial(0);
                game.OpenMenu();
                PauseMusicStream(game.music);
                BeginDrawing();
                DrawTutorialScreen(font, game, settings, tutorialLesson, tutorialStep, 0.0);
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
                DrawFxPreviewScreen(font, game, settings.shake, previewAutoDrop);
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
                if (profileName.empty()) nameMessage = "SAVE A NAME BEFORE PLAY";
                else
                {
                    game.StartNewGame(selected);
                    inMenu = false;
                    saveFailed = false;
                    if (settings.music) ResumeMusicStream(game.music);
                    lastUpdateTime = GetTime();
                }
            }
            BeginDrawing();
            DrawStartMenu(font, selected, profileName, nameDraft, editingName, nameMessage);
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
                escapeReturnedToMenu = IsKeyDown(KEY_ESCAPE);
                game.OpenMenu();
                BeginDrawing();
                DrawStartMenu(font, selected, profileName, nameDraft, editingName, nameMessage);
                EndDrawing();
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
            bool manualDrop = IsKeyPressed(settings.keys[static_cast<int>(Action::Drop)]) ||
                              (clicked && CheckCollisionPointRec(mouse, PREVIEW_DROP));
            bool repeatedDrop = (previewAutoDrop || IsKeyDown(settings.keys[static_cast<int>(Action::Drop)])) && now >= previewAutoAt;
            if (!game.PreviewBlockHidden() && (manualDrop || repeatedDrop))
            {
                game.HardDrop();
                previewNextAt = now + 0.45;
                previewAutoAt = previewNextAt + 0.28;
            }
            BeginDrawing();
            DrawFxPreviewScreen(font, game, settings.shake, previewAutoDrop);
            EndDrawing();
            continue;
        }
        if (game.gameOver && IsKeyDown(KEY_TAB))
        {
            BeginDrawing();
            ClearBackground(darkBlue);
            DrawMatchStats(font, game);
            EndDrawing();
            continue;
        }
        game.UpdateStatisticsTime(GetFrameTime());
        bool wasPaused = game.paused;
        bool wasGameOver = game.gameOver;
        if (IsKeyPressed(KEY_F4) ||
            (clicked && !game.paused && !game.gameOver && CheckCollisionPointRec(mouse, GAME_FX)))
            game.CycleLightningColorMode();
        if (game.gameOver && IsKeyPressed(KEY_ESCAPE))
        {
            inMenu = true;
            game.OpenMenu();
            PauseMusicStream(game.music);
            continue;
        }
        if (!game.gameOver && (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(settings.keys[static_cast<int>(Action::Pause)]) ||
                               IsKeyPressed(KEY_F1)))
        {
            game.TogglePause();
            if (game.paused) game.OpenMenu();
        }
        OverlayAction action = clicked && (game.paused || game.gameOver)
                                   ? OverlayActionAt(mouse) : OverlayAction::None;
        if (action == OverlayAction::Sound)
        {
            settings.effects = !settings.effects; settings.music = settings.effects;
            game.SetSettings(settings); settings.Save();
        }
        else if (action == OverlayAction::Shake) { settings.shake = !settings.shake; settings.Save(); }
        else if (action == OverlayAction::Home || IsKeyPressed(KEY_F2))
        {
            inMenu = true;
            game.OpenMenu();
            PauseMusicStream(game.music);
            continue;
        }
        else if (action == OverlayAction::Restart)
        {
            game.StartNewGame(game.GetDifficulty());
            if (settings.music) ResumeMusicStream(game.music);
            saveFailed = false;
        }
        else if (action == OverlayAction::Resume && game.paused) game.TogglePause();
        if (game.gameOver && IsKeyPressed(KEY_ENTER)) {
            game.StartNewGame(game.GetDifficulty());
            if (settings.music) ResumeMusicStream(game.music);
            saveFailed = false;
        }
        bool hardDropPressed = !game.paused && !game.gameOver && IsKeyPressed(settings.keys[static_cast<int>(Action::Drop)]);
        game.HandleInput();
        // Restart the fall interval after pause, resume, or hard drop.
        if(game.paused || game.gameOver || wasPaused != game.paused ||
           hardDropPressed || game.holdActivated ||
           (wasGameOver && !game.gameOver))
            lastUpdateTime = GetTime();
        else if(EventTriggered(game.GetDropInterval()))
            game.MoveBlockDown();
        game.UpdateLockDelay();
        if (!wasGameOver && game.gameOver && game.score > 0)
        {
            saveFailed = !scores.Add(game.score, game.GetLinesCleared(),
                                     static_cast<int>(game.GetDifficulty()), profileName);
            PauseMusicStream(game.music);
            game.OpenMenu();
        }
        else if (!wasGameOver && game.gameOver) game.OpenMenu();
        BeginDrawing();
        ClearBackground(darkBlue);
        Vector2 shake = settings.shake && !game.paused && !game.gameOver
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
        DrawFittedText(font, Settings::KeyName(settings.keys[static_cast<int>(Action::Hold)]).c_str(),
                       {510,219,180,32},25,WHITE);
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
        DrawHighScoreBadge(font, std::max(scores.BestFor(profileName), game.score));
        DrawFittedText(font, ("PROFILE " + profileName).c_str(), {510, 390, 180, 34}, 21, WHITE);
        DrawFittedText(font, (string(DifficultyName(game.GetDifficulty())) + "  LV " +
                       to_string(game.GetLevel())).c_str(), {320,400,170,38}, 27, WHITE);
        if (!saveFailed)
            DrawFittedText(font, ("LINES " + to_string(game.GetLinesCleared())).c_str(),
                           {320,437,170,33}, 23, WHITE);
        DrawFittedText(font,"Next",{320,172,170,45},38,WHITE);
        game.Draw();
        EndMode2D();
        if (game.paused || game.gameOver)
            DrawPauseOverlay(font, game.gameOver, !(settings.music && settings.effects), settings.shake, saveFailed);
        EndDrawing();
    }

    UnloadFont(font);
    CloseWindow();
    return 0;
}
