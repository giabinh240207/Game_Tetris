#pragma once
#include <array>
#include <raylib.h>
#include "UIConstants.h"

enum class IconKind {
    Settings,
    Guide,
    Back,
    SoundOn,
    SoundOff
};

class AssetManager {
public:
    AssetManager();
    ~AssetManager();

    AssetManager(const AssetManager&) = delete;
    AssetManager& operator=(const AssetManager&) = delete;

    const Font& GetFont() const { return pixelFont; }

    void DrawBackground() const;
    void DrawLogo(float centerX, float topY, float scale = 1.0f) const;
    void DrawBoardFrame(int boardX, int boardY) const;
    void DrawBlockTile(int cellId, float x, float y, float size = static_cast<float>(UI::CELL_SIZE), Color tint = WHITE) const;
    void DrawButton(Rectangle bounds, bool highlighted, Color tint = WHITE) const;
    void DrawIcon(IconKind kind, Rectangle dest, Color tint = WHITE) const;
    void DrawArcadePanel(Rectangle bounds, Color borderColor = UI::PANEL_BORDER_HI, Color fillColor = UI::PANEL_BG) const;

    Vector2 LogoSize() const;

private:
    Texture2D LoadPixelTexture(const char* path);
    void UnloadSafe(Texture2D& texture);

    Font pixelFont = {};
    bool ownsFont = false;

    std::array<Texture2D, 8> blockTiles = {};
    Texture2D blocksSheet = {};
    Texture2D logoTexture = {};
    Texture2D btnNormal = {};
    Texture2D btnHover = {};
    Texture2D iconSettings = {};
    Texture2D iconGuide = {};
    Texture2D iconBack = {};
    Texture2D iconSoundOn = {};
    Texture2D iconSoundOff = {};
    Texture2D bgMenu = {};
    Texture2D boardFrame = {};
};
