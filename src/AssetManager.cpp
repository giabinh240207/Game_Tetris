#include "AssetManager.h"
#include <algorithm>
#include "colors.h"

AssetManager::AssetManager() {
    if (FileExists("Font/PressStart2P-Regular.ttf")) {
        pixelFont = LoadFontEx("Font/PressStart2P-Regular.ttf", UI::FONT_LOAD_SIZE, nullptr, 0);
        ownsFont = pixelFont.texture.id != 0;
    } else if (FileExists("Font/monogram.ttf")) {
        pixelFont = LoadFontEx("Font/monogram.ttf", 64, nullptr, 0);
        ownsFont = pixelFont.texture.id != 0;
    } else {
        pixelFont = GetFontDefault();
        ownsFont = false;
    }

    if (pixelFont.texture.id != 0) {
        SetTextureFilter(pixelFont.texture, TEXTURE_FILTER_POINT);
    }

    const char* tilePaths[8] = {
        "Assets/block_empty.png",
        "Assets/block_l.png",
        "Assets/block_j.png",
        "Assets/block_i.png",
        "Assets/block_o.png",
        "Assets/block_s.png",
        "Assets/block_t.png",
        "Assets/block_z.png"
    };
    for (int i = 0; i < 8; ++i) {
        blockTiles[i] = LoadPixelTexture(tilePaths[i]);
    }

    blocksSheet = LoadPixelTexture("Assets/blocks_sheet.png");
    logoTexture = LoadPixelTexture("Assets/logo_tetris.png");
    btnNormal = LoadPixelTexture("Assets/btn_normal.png");
    btnHover = LoadPixelTexture("Assets/btn_hover.png");
    iconSettings = LoadPixelTexture("Assets/icon_settings.png");
    iconGuide = LoadPixelTexture("Assets/icon_guide.png");
    iconBack = LoadPixelTexture("Assets/icon_back.png");
    iconSoundOn = LoadPixelTexture("Assets/icon_sound_on.png");
    iconSoundOff = LoadPixelTexture("Assets/icon_sound_off.png");
    bgMenu = LoadPixelTexture("Assets/bg_menu.png");
    boardFrame = LoadPixelTexture("Assets/board_frame.png");
}

AssetManager::~AssetManager() {
    for (Texture2D& tex : blockTiles) {
        UnloadSafe(tex);
    }
    UnloadSafe(blocksSheet);
    UnloadSafe(logoTexture);
    UnloadSafe(btnNormal);
    UnloadSafe(btnHover);
    UnloadSafe(iconSettings);
    UnloadSafe(iconGuide);
    UnloadSafe(iconBack);
    UnloadSafe(iconSoundOn);
    UnloadSafe(iconSoundOff);
    UnloadSafe(bgMenu);
    UnloadSafe(boardFrame);

    if (ownsFont && pixelFont.texture.id != 0) {
        UnloadFont(pixelFont);
        pixelFont = {};
        ownsFont = false;
    }
}

Texture2D AssetManager::LoadPixelTexture(const char* path) {
    if (!FileExists(path)) {
        return {};
    }
    Texture2D tex = LoadTexture(path);
    if (tex.id != 0) {
        SetTextureFilter(tex, TEXTURE_FILTER_POINT);
    }
    return tex;
}

void AssetManager::UnloadSafe(Texture2D& texture) {
    if (texture.id != 0) {
        UnloadTexture(texture);
        texture = {};
    }
}

void AssetManager::DrawBackground() const {
    ClearBackground(UI::BG_DEEP);
    if (bgMenu.id != 0) {
        Rectangle src = {0.0f, 0.0f, static_cast<float>(bgMenu.width), static_cast<float>(bgMenu.height)};
        Rectangle dst = {0.0f, 0.0f, static_cast<float>(UI::WINDOW_WIDTH), static_cast<float>(UI::WINDOW_HEIGHT)};
        DrawTexturePro(bgMenu, src, dst, {0.0f, 0.0f}, 0.0f, WHITE);
    }
}

Vector2 AssetManager::LogoSize() const {
    if (logoTexture.id != 0) {
        return {static_cast<float>(logoTexture.width), static_cast<float>(logoTexture.height)};
    }
    return {432.0f, 108.0f};
}

void AssetManager::DrawLogo(float centerX, float topY, float scale) const {
    if (logoTexture.id != 0) {
        float w = static_cast<float>(logoTexture.width) * scale;
        float h = static_cast<float>(logoTexture.height) * scale;
        Rectangle src = {0.0f, 0.0f, static_cast<float>(logoTexture.width), static_cast<float>(logoTexture.height)};
        Rectangle dst = {centerX - w * 0.5f, topY, w, h};
        DrawTexturePro(logoTexture, src, dst, {0.0f, 0.0f}, 0.0f, WHITE);
    } else {
        const char* title = "TETRIS";
        Vector2 sz = MeasureTextEx(pixelFont, title, UI::FONT_TITLE * 1.5f, UI::FONT_SPACING);
        DrawTextEx(pixelFont, title, {centerX - sz.x * 0.5f, topY + 20.0f},
                   UI::FONT_TITLE * 1.5f, UI::FONT_SPACING, UI::ACCENT_CYAN);
    }
}

void AssetManager::DrawBoardFrame(int boardX, int boardY) const {
    int frameX = boardX - UI::BOARD_BEZEL;
    int frameY = boardY - UI::BOARD_BEZEL;
    if (boardFrame.id != 0) {
        DrawTexture(boardFrame, frameX, frameY, WHITE);
    } else {
        Rectangle outer = {
            static_cast<float>(frameX),
            static_cast<float>(frameY),
            static_cast<float>(UI::BOARD_WIDTH + UI::BOARD_BEZEL * 2),
            static_cast<float>(UI::BOARD_HEIGHT + UI::BOARD_BEZEL * 2)
        };
        DrawArcadePanel(outer, UI::ACCENT_CYAN, UI::PANEL_INNER);
    }
}

void AssetManager::DrawBlockTile(int cellId, float x, float y, float size, Color tint) const {
    int clamped = std::clamp(cellId, 0, 7);
    const Texture2D& tile = blockTiles[clamped];
    if (tile.id != 0) {
        Rectangle src = {0.0f, 0.0f, static_cast<float>(tile.width), static_cast<float>(tile.height)};
        Rectangle dst = {x, y, size, size};
        DrawTexturePro(tile, src, dst, {0.0f, 0.0f}, 0.0f, tint);
    } else if (blocksSheet.id != 0) {
        Rectangle src = {static_cast<float>(clamped * UI::CELL_SIZE), 0.0f,
                         static_cast<float>(UI::CELL_SIZE), static_cast<float>(UI::CELL_SIZE)};
        Rectangle dst = {x, y, size, size};
        DrawTexturePro(blocksSheet, src, dst, {0.0f, 0.0f}, 0.0f, tint);
    } else {
        auto colors = GetCellColors();
        DrawRectangleRec({x, y, size - 1.0f, size - 1.0f}, colors[clamped]);
    }
}

void AssetManager::DrawButton(Rectangle bounds, bool highlighted, Color tint) const {
    const Texture2D& tex = highlighted ? btnHover : btnNormal;
    if (tex.id != 0) {
        NPatchInfo patch = {
            {0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height)},
            UI::BTN_SLICE_MARGIN,
            UI::BTN_SLICE_MARGIN,
            UI::BTN_SLICE_MARGIN,
            UI::BTN_SLICE_MARGIN,
            NPATCH_NINE_PATCH
        };
        DrawTextureNPatch(tex, patch, bounds, {0.0f, 0.0f}, 0.0f, tint);
    } else {
        DrawArcadePanel(bounds, highlighted ? UI::ACCENT_CYAN : UI::PANEL_BORDER_HI, UI::PANEL_BG);
    }
}

void AssetManager::DrawIcon(IconKind kind, Rectangle dest, Color tint) const {
    const Texture2D* tex = nullptr;
    switch (kind) {
        case IconKind::Settings: tex = &iconSettings; break;
        case IconKind::Guide: tex = &iconGuide; break;
        case IconKind::Back: tex = &iconBack; break;
        case IconKind::SoundOn: tex = &iconSoundOn; break;
        case IconKind::SoundOff: tex = &iconSoundOff; break;
    }
    if (tex != nullptr && tex->id != 0) {
        Rectangle src = {0.0f, 0.0f, static_cast<float>(tex->width), static_cast<float>(tex->height)};
        DrawTexturePro(*tex, src, dest, {0.0f, 0.0f}, 0.0f, tint);
    }
}

void AssetManager::DrawArcadePanel(Rectangle bounds, Color borderColor, Color fillColor) const {
    // Crisp dark 2D retro pixel-chamfered box
    DrawRectangleRec({bounds.x + 2.0f, bounds.y, bounds.width - 4.0f, bounds.height}, UI::PANEL_BORDER_LO);
    DrawRectangleRec({bounds.x, bounds.y + 2.0f, bounds.width, bounds.height - 4.0f}, UI::PANEL_BORDER_LO);

    DrawRectangleRec({bounds.x + 2.0f, bounds.y + 2.0f, bounds.width - 4.0f, bounds.height - 4.0f}, borderColor);
    DrawRectangleRec({bounds.x + 4.0f, bounds.y + 4.0f, bounds.width - 8.0f, bounds.height - 8.0f}, fillColor);

    // Subtle inner shadow line along top
    DrawRectangleRec({bounds.x + 4.0f, bounds.y + 4.0f, bounds.width - 8.0f, 2.0f},
                     Fade(WHITE, 0.06f));
}
