#include <raylib.h>
#include "AssetManager.h"
#include "Game.h"
#include "ScoreStore.h"
#include "UIConstants.h"
#include "UIManager.h"

int main() {
    InitWindow(UI::WINDOW_WIDTH, UI::WINDOW_HEIGHT, "TETRIS - Retro Pixel Arcade");
    SetExitKey(KEY_NULL);
    SetTargetFPS(UI::TARGET_FPS);

    {
        // Scoped before CloseWindow() so RAII destructors unload OpenGL/Audio resources safely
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
