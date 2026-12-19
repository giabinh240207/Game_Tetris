#pragma once
#include <raylib.h>

namespace UI {

// Dynamic Window Dimensions
// 1) Compact 520 x 600 Arcade Menu Window (MAIN_MENU, SOLO_DIFFICULTY, SETTINGS, GUIDE, HIGHSCORES)
constexpr int MENU_WINDOW_WIDTH = 520;
constexpr int MENU_WINDOW_HEIGHT = 600;

// 2) Balanced Solo In-Game Window (PLAYING, PAUSED, GAME_OVER)
constexpr int GAME_WINDOW_WIDTH = 600;
constexpr int GAME_WINDOW_HEIGHT = 680;

// 3) Wide Dual-Board Window (TWO PLAYERS / PLAY VS AI)
constexpr int VERSUS_WINDOW_WIDTH = 920;
constexpr int VERSUS_WINDOW_HEIGHT = 680;

constexpr int TARGET_FPS = 60;

// 20x10 Playfield Metrics inside 600x680 In-Game Window
constexpr int GRID_ROWS = 20;
constexpr int GRID_COLS = 10;
constexpr int CELL_SIZE = 30;
constexpr int DANGER_ZONE_ROWS = 4;
constexpr int BOARD_WIDTH = GRID_COLS * CELL_SIZE;   // 300 px
constexpr int BOARD_HEIGHT = GRID_ROWS * CELL_SIZE;  // 600 px
constexpr int BOARD_BEZEL = 10;

constexpr int BOARD_X = 150;
constexpr int BOARD_Y = 40;

// Versus (PLAY VS AI) board origins inside 920x680 window
constexpr int VERSUS_PLAYER_BOARD_X = 150;
constexpr int VERSUS_CPU_BOARD_X = 476;
constexpr int VERSUS_BOARD_Y = 40;

// Grid cell value used for garbage rows sent between versus boards
constexpr int GARBAGE_CELL_ID = 8;

// Side HUD Columns inside 600x680 In-Game Window (Left: 14..126, Right: 474..586)
constexpr int SOLO_HUD_X = 474;
constexpr int SOLO_HUD_W = 112;

// Pixel Font Sizes (Press Start 2P)
constexpr int FONT_LOAD_SIZE = 32;
constexpr float FONT_HERO = 34.0f;
constexpr float FONT_TITLE = 22.0f;
constexpr float FONT_HEADING = 16.0f;
constexpr float FONT_BUTTON = 13.0f;
constexpr float FONT_BODY = 11.0f;
constexpr float FONT_SMALL = 9.0f;
constexpr float FONT_TINY = 8.0f;
constexpr float FONT_SPACING = 1.0f;
constexpr float FONT_TEXT = 12.0f;    // Chữ chính trong menu, bảng, nút phụ
constexpr float FONT_LABEL = 10.0f;   // Nhãn phụ (SCORE, LINES, ...)
constexpr float FONT_STAT = 16.0f;    // Giá trị chỉ số trong ván chơi

// Difficulty Base Drop Intervals (seconds per step)
constexpr double DROP_INTERVAL_EASY = 0.45;
constexpr double DROP_INTERVAL_MEDIUM = 0.25;
constexpr double DROP_INTERVAL_HARD = 0.10;
constexpr double DROP_INTERVAL_MIN = 0.05;
constexpr double LEVEL_SPEED_FACTOR = 0.88;

// Sheet-Matched Retro Color Palette (#151826 / #121324)
constexpr Color BG_DEEP = {18, 19, 34, 255};          // #121322
constexpr Color BG_WELL = {21, 24, 38, 255};          // #151826 (Exact sheet interior)
constexpr Color BG_GRID_LINE = {29, 34, 54, 255};     // Subtle recessed cell line
constexpr Color SLATE_LIGHT = {144, 152, 174, 255};   // Frame highlight
constexpr Color SLATE_DARK = {68, 74, 96, 255};       // Frame shadow

constexpr Color CREAM_TITLE = {246, 238, 206, 255};   // Exact cream header color from Sheet 1
constexpr Color ACCENT_CYAN = {74, 218, 236, 255};
constexpr Color ACCENT_GOLD = {246, 204, 58, 255};
constexpr Color ACCENT_ORANGE = {232, 134, 46, 255};
constexpr Color ACCENT_GREEN = {76, 198, 78, 255};
constexpr Color ACCENT_RED = {216, 64, 64, 255};
constexpr Color ACCENT_PURPLE = {174, 82, 214, 255};

constexpr Color TEXT_PRIMARY = {244, 244, 248, 255};
constexpr Color TEXT_MUTED = {158, 168, 196, 255};
constexpr Color TEXT_DIM = {98, 108, 138, 255};
constexpr Color OVERLAY_BACKDROP = {8, 10, 18, 210};

}  // namespace UI
