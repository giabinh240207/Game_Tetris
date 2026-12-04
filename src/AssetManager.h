#pragma once
#include <array>
#include <raylib.h>
#include "UIConstants.h"

enum class SpriteId {
    ModeIcon1P,
    ModeIcon2P,
    ModeIconAI,
    BtnSinglePlayer,
    BtnTwoPlayers,
    BtnPlayVsAI,
    BtnEasy,
    BtnMedium,
    BtnHard,
    BtnSettings,
    BtnGuide,
    BtnStart,
    BtnRetry,
    BtnPause,
    FrameBoard,
    FrameScore,
    FrameNext,
    FrameHold,
    PanelModal,
    TitleTetrisRetro,
    TitleGameOver,
    TitlePause,
    IconBack,
    IconNext,
    IconGear,
    IconQuestion,
    IconRobot,
    IconPerson,
    IconHeart,
    IconStarGold,
    IconStarOrange,
    IconArrowLeft,
    IconArrowRight,
    Count
};

class AssetManager {
public:
    AssetManager();
    ~AssetManager();

    AssetManager(const AssetManager&) = delete;
    AssetManager& operator=(const AssetManager&) = delete;

    const Font& GetFont() const { return pixelFont; }
    const Texture2D& GetSprite(SpriteId id) const;

    // Tile rendering (SINGLE TILES, GHOST PIECES)
    void DrawEmptyCell(float x, float y, float size = static_cast<float>(UI::CELL_SIZE)) const;
    void DrawBlockTile(int blockId, float x, float y, float size = static_cast<float>(UI::CELL_SIZE), Color tint = WHITE) const;
    void DrawGhostTile(int blockId, float x, float y, float size = static_cast<float>(UI::CELL_SIZE)) const;

    // Frame & Button rendering from Sheet 1
    void DrawSprite(SpriteId id, Rectangle dest, Color tint = WHITE) const;
    void DrawSpriteButton(SpriteId id, Rectangle bounds, bool hoveredOrSelected, bool pressed = false) const;
    void DrawBoardFrame(int boardX, int boardY, int boardW = UI::BOARD_WIDTH, int boardH = UI::BOARD_HEIGHT) const;
    void DrawModalPanel(Rectangle bounds) const;

private:
    Texture2D LoadPixelTexture(const char* path);
    void UnloadSafe(Texture2D& texture);

    Font pixelFont = {};
    bool ownsFont = false;

    // Index 1..7 -> L(orange), J(blue), I(cyan), O(yellow), S(green), T(purple), Z(red)
    std::array<Texture2D, 8> blockTiles = {};
    Texture2D ghostTile = {};
    std::array<Texture2D, static_cast<int>(SpriteId::Count)> sprites = {};
};
