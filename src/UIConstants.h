#pragma once
#include <raylib.h>

namespace UI {

// Window & Timing
constexpr int WINDOW_WIDTH = 860;
constexpr int WINDOW_HEIGHT = 680;
constexpr int TARGET_FPS = 60;

// Grid & Playfield Layout (Symmetric 860x680 Arcade Cabinet Layout)
constexpr int GRID_ROWS = 20;
constexpr int GRID_COLS = 10;
constexpr int CELL_SIZE = 30;
constexpr int BOARD_WIDTH = GRID_COLS * CELL_SIZE;   // 300 px
constexpr int BOARD_HEIGHT = GRID_ROWS * CELL_SIZE;  // 600 px
constexpr int BOARD_BEZEL = 12;

constexpr int BOARD_X = (WINDOW_WIDTH - BOARD_WIDTH) / 2;    // 280 px
constexpr int BOARD_Y = (WINDOW_HEIGHT - BOARD_HEIGHT) / 2;  // 40 px
constexpr int BOARD_FRAME_X = BOARD_X - BOARD_BEZEL;         // 268 px
constexpr int BOARD_FRAME_Y = BOARD_Y - BOARD_BEZEL;         // 28 px

// Side HUD Columns
constexpr int HUD_MARGIN = 28;
constexpr int HUD_COL_WIDTH = 220;
constexpr int LEFT_HUD_X = HUD_MARGIN;                                  // 28 px
constexpr int RIGHT_HUD_X = WINDOW_WIDTH - HUD_MARGIN - HUD_COL_WIDTH;  // 612 px

// 9-Slice Button Margin
constexpr int BTN_SLICE_MARGIN = 12;

// Pixel Font Sizes (Multiples / Clean Steps for Press Start 2P)
constexpr int FONT_LOAD_SIZE = 32;
constexpr float FONT_TITLE = 28.0f;
constexpr float FONT_HEADING = 20.0f;
constexpr float FONT_BUTTON = 15.0f;
constexpr float FONT_BODY = 12.0f;
constexpr float FONT_SMALL = 10.0f;
constexpr float FONT_TINY = 8.0f;
constexpr float FONT_SPACING = 1.0f;

// Difficulty Base Drop Intervals (seconds per row)
constexpr double DROP_INTERVAL_EASY = 0.45;
constexpr double DROP_INTERVAL_MEDIUM = 0.25;
constexpr double DROP_INTERVAL_HARD = 0.10;
constexpr double DROP_INTERVAL_MIN = 0.05;
constexpr double LEVEL_SPEED_FACTOR = 0.88;

// Dark 2D Retro Arcade Color Palette
constexpr Color BG_DEEP = {13, 14, 21, 255};          // #0D0E15
constexpr Color PANEL_BG = {21, 24, 40, 255};         // #151828
constexpr Color PANEL_INNER = {14, 17, 29, 255};      // #0E111D
constexpr Color PANEL_HEADER = {28, 34, 58, 255};     // #1C223A
constexpr Color PANEL_BORDER_HI = {62, 78, 128, 255};
constexpr Color PANEL_BORDER_LO = {9, 11, 19, 255};

constexpr Color ACCENT_CYAN = {72, 240, 255, 255};
constexpr Color ACCENT_GOLD = {255, 216, 76, 255};
constexpr Color ACCENT_GREEN = {68, 232, 102, 255};
constexpr Color ACCENT_ORANGE = {255, 152, 56, 255};
constexpr Color ACCENT_RED = {244, 72, 88, 255};
constexpr Color ACCENT_MAGENTA = {206, 98, 255, 255};

constexpr Color TEXT_PRIMARY = {238, 244, 255, 255};
constexpr Color TEXT_MUTED = {148, 166, 206, 255};
constexpr Color TEXT_DIM = {92, 108, 148, 255};
constexpr Color OVERLAY_BACKDROP = {7, 9, 16, 222};

}  // namespace UI
