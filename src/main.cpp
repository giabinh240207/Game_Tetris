#include <algorithm>
#include <raylib.h>
#include "AssetManager.h"
#include "Game.h"
#include "ScoreStore.h"
#include "UIConstants.h"
#include "UIManager.h"

int main() {
    // Launch in compact 520 x 600 portrait arcade layout for the Opening Menu
    InitWindow(UI::MENU_WINDOW_WIDTH, UI::MENU_WINDOW_HEIGHT, "TETRIS RETRO v2.0 - SS004");
    SetExitKey(KEY_NULL);
    SetTargetFPS(UI::TARGET_FPS);

    // Center initial portrait window on active monitor
    int monitor = GetCurrentMonitor();
    Vector2 monPos = GetMonitorPosition(monitor);
    int monW = GetMonitorWidth(monitor);
    int monH = GetMonitorHeight(monitor);
    if (monW > 0 && monH > 0) {
        int posX = static_cast<int>(monPos.x) + std::max(0, (monW - UI::MENU_WINDOW_WIDTH) / 2);
        int posY = static_cast<int>(monPos.y) + std::max(28, (monH - UI::MENU_WINDOW_HEIGHT) / 2);
        SetWindowPosition(posX, posY);
    }

    {
        // Scoped before CloseWindow() for clean RAII resource destruction
        AssetManager assets;
        Game game;
        ScoreStore scores;
        UIManager ui(game, assets, scores);

        while (!WindowShouldClose() && !ui.ShouldExit()) {
            ui.Update();
            BeginDrawing();
            ui.Draw();
            EndDrawing();
        }
    }

    CloseWindow();
    return 0;
}
