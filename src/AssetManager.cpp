#include "AssetManager.h"
#include <algorithm>
#include <cmath>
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

    // Map Block::id (1..7) to the exact 7 SINGLE TILES sliced from Sheet 1:
    // 1=L(orange), 2=J(blue), 3=I(cyan), 4=O(yellow), 5=S(green), 6=T(purple), 7=Z(red)
    blockTiles[1] = LoadPixelTexture("Assets/sprites/tile_orange.png");
    blockTiles[2] = LoadPixelTexture("Assets/sprites/tile_blue.png");
    blockTiles[3] = LoadPixelTexture("Assets/sprites/tile_cyan.png");
    blockTiles[4] = LoadPixelTexture("Assets/sprites/tile_yellow.png");
    blockTiles[5] = LoadPixelTexture("Assets/sprites/tile_green.png");
    blockTiles[6] = LoadPixelTexture("Assets/sprites/tile_purple.png");
    blockTiles[7] = LoadPixelTexture("Assets/sprites/tile_red.png");

    ghostTile = LoadPixelTexture("Assets/sprites/tile_ghost.png");

    auto load = [&](SpriteId id, const char* path) {
        sprites[static_cast<int>(id)] = LoadPixelTexture(path);
    };

    load(SpriteId::ModeIcon1P,       "Assets/sprites/mode_icon_1p.png");
    load(SpriteId::ModeIcon2P,       "Assets/sprites/mode_icon_2p.png");
    load(SpriteId::ModeIconAI,       "Assets/sprites/mode_icon_ai.png");
    load(SpriteId::BtnSinglePlayer,  "Assets/sprites/btn_single_player.png");
    load(SpriteId::BtnTwoPlayers,    "Assets/sprites/btn_two_players.png");
    load(SpriteId::BtnPlayVsAI,      "Assets/sprites/btn_play_vs_ai.png");
    load(SpriteId::BtnEasy,          "Assets/sprites/btn_easy.png");
    load(SpriteId::BtnMedium,        "Assets/sprites/btn_medium.png");
    load(SpriteId::BtnHard,          "Assets/sprites/btn_hard.png");
    load(SpriteId::BtnSettings,      "Assets/sprites/btn_settings.png");
    load(SpriteId::BtnGuide,         "Assets/sprites/btn_guide.png");
    load(SpriteId::BtnStart,         "Assets/sprites/btn_start.png");
    load(SpriteId::BtnRetry,         "Assets/sprites/btn_retry.png");
    load(SpriteId::BtnPause,         "Assets/sprites/btn_pause.png");
    load(SpriteId::FrameBoard,       "Assets/sprites/frame_board.png");
    load(SpriteId::FrameScore,       "Assets/sprites/frame_score.png");
    load(SpriteId::FrameNext,        "Assets/sprites/frame_next.png");
    load(SpriteId::FrameHold,        "Assets/sprites/frame_hold.png");
    load(SpriteId::PanelModal,       "Assets/sprites/panel_modal.png");
    load(SpriteId::TitleTetrisRetro, "Assets/sprites/title_tetris_retro.png");
    load(SpriteId::TitleGameOver,    "Assets/sprites/title_gameover.png");
    load(SpriteId::TitlePause,       "Assets/sprites/title_pause.png");
    load(SpriteId::IconBack,         "Assets/sprites/icon_back.png");
    load(SpriteId::IconNext,         "Assets/sprites/icon_next.png");
    load(SpriteId::IconGear,         "Assets/sprites/icon_gear.png");
    load(SpriteId::IconQuestion,     "Assets/sprites/icon_question.png");
    load(SpriteId::IconRobot,        "Assets/sprites/icon_robot.png");
    load(SpriteId::IconPerson,       "Assets/sprites/icon_person.png");
    load(SpriteId::IconHeart,        "Assets/sprites/icon_heart.png");
    load(SpriteId::IconStarGold,     "Assets/sprites/icon_star_gold.png");
    load(SpriteId::IconStarOrange,   "Assets/sprites/icon_star_orange.png");
    load(SpriteId::IconArrowLeft,    "Assets/sprites/icon_arrow_left.png");
    load(SpriteId::IconArrowRight,   "Assets/sprites/icon_arrow_right.png");
}

AssetManager::~AssetManager() {
    for (Texture2D& tex : blockTiles) UnloadSafe(tex);
    UnloadSafe(ghostTile);
    for (Texture2D& tex : sprites) UnloadSafe(tex);

    if (ownsFont && pixelFont.texture.id != 0) {
        UnloadFont(pixelFont);
        pixelFont = {};
        ownsFont = false;
    }
}

Texture2D AssetManager::LoadPixelTexture(const char* path) {
    if (!FileExists(path)) return {};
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

const Texture2D& AssetManager::GetSprite(SpriteId id) const {
    return sprites[static_cast<int>(id)];
}

void AssetManager::DrawEmptyCell(float x, float y, float size) const {
    DrawRectangleRec({x, y, size, size}, UI::BG_WELL);
    DrawRectangleLinesEx({x, y, size, size}, 1.0f, UI::BG_GRID_LINE);
}

void AssetManager::DrawBlockTile(int blockId, float x, float y, float size, Color tint) const {
    if (blockId == UI::GARBAGE_CELL_ID) {
        // Garbage row tile: flat slate block with a simple pixel bevel
        float px = std::floor(x);
        float py = std::floor(y);
        float s = size - 1.0f;
        DrawRectangleRec({px, py, s, s}, garbageGray);
        DrawRectangleRec({px, py, s, 3.0f}, {124, 132, 156, 255});
        DrawRectangleRec({px, py, 3.0f, s}, {124, 132, 156, 255});
        DrawRectangleRec({px, py + s - 3.0f, s, 3.0f}, {46, 50, 66, 255});
        DrawRectangleRec({px + s - 3.0f, py, 3.0f, s}, {46, 50, 66, 255});
        return;
    }
    if (blockId <= 0 || blockId > 7) {
        DrawEmptyCell(x, y, size);
        return;
    }
    const Texture2D& tile = blockTiles[blockId];
    if (tile.id != 0) {
        Rectangle src = {0.0f, 0.0f, static_cast<float>(tile.width), static_cast<float>(tile.height)};
        Rectangle dst = {std::floor(x), std::floor(y), size, size};
        DrawTexturePro(tile, src, dst, {0.0f, 0.0f}, 0.0f, tint);
    } else {
        auto cols = GetCellColors();
        DrawRectangleRec({x, y, size - 1.0f, size - 1.0f}, cols[blockId]);
    }
}

void AssetManager::DrawGhostTile(int blockId, float x, float y, float size) const {
    auto cols = GetCellColors();
    Color pieceCol = cols[std::clamp(blockId, 1, 7)];
    pieceCol.a = 215;
    if (ghostTile.id != 0) {
        Rectangle src = {0.0f, 0.0f, static_cast<float>(ghostTile.width), static_cast<float>(ghostTile.height)};
        Rectangle dst = {std::floor(x), std::floor(y), size, size};
        DrawTexturePro(ghostTile, src, dst, {0.0f, 0.0f}, 0.0f, pieceCol);
    } else {
        DrawRectangleLinesEx({x + 1.0f, y + 1.0f, size - 2.0f, size - 2.0f}, 2.0f, pieceCol);
    }
}

void AssetManager::DrawSprite(SpriteId id, Rectangle dest, Color tint) const {
    const Texture2D& tex = GetSprite(id);
    if (tex.id != 0) {
        Rectangle src = {0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height)};
        Rectangle aligned = {std::floor(dest.x), std::floor(dest.y), std::floor(dest.width), std::floor(dest.height)};
        DrawTexturePro(tex, src, aligned, {0.0f, 0.0f}, 0.0f, tint);
    }
}

void AssetManager::DrawSpriteButton(SpriteId id, Rectangle bounds, bool hoveredOrSelected, bool pressed) const {
    Rectangle drawRect = bounds;
    if (pressed) {
        drawRect.y += 2.0f;
    }

    DrawSprite(id, drawRect, WHITE);

    if (hoveredOrSelected) {
        // Subtle luminous arcade hover pass + crisp pixel focus brackets
        BeginBlendMode(BLEND_ADDITIVE);
        DrawSprite(id, drawRect, {70, 70, 55, 255});
        EndBlendMode();

        Color bracketCol = UI::ACCENT_GOLD;
        float bx = std::floor(drawRect.x - 3.0f);
        float by = std::floor(drawRect.y - 3.0f);
        float bw = std::floor(drawRect.width + 6.0f);
        float bh = std::floor(drawRect.height + 6.0f);
        float len = 8.0f;
        // Top-left & Top-right pixel corner brackets
        DrawRectangleRec({bx, by, len, 2.0f}, bracketCol);
        DrawRectangleRec({bx, by, 2.0f, len}, bracketCol);
        DrawRectangleRec({bx + bw - len, by, len, 2.0f}, bracketCol);
        DrawRectangleRec({bx + bw - 2.0f, by, 2.0f, len}, bracketCol);
        // Bottom-left & Bottom-right pixel corner brackets
        DrawRectangleRec({bx, by + bh - 2.0f, len, 2.0f}, bracketCol);
        DrawRectangleRec({bx, by + bh - len, 2.0f, len}, bracketCol);
        DrawRectangleRec({bx + bw - len, by + bh - 2.0f, len, 2.0f}, bracketCol);
        DrawRectangleRec({bx + bw - 2.0f, by + bh - len, 2.0f, len}, bracketCol);
    }
}

void AssetManager::DrawBoardFrame(int boardX, int boardY, int boardW, int boardH) const {
    const Texture2D& tex = GetSprite(SpriteId::FrameBoard);
    Rectangle dst = {
        static_cast<float>(boardX - UI::BOARD_BEZEL),
        static_cast<float>(boardY - UI::BOARD_BEZEL),
        static_cast<float>(boardW + UI::BOARD_BEZEL * 2),
        static_cast<float>(boardH + UI::BOARD_BEZEL * 2)
    };
    if (tex.id != 0) {
        NPatchInfo patch = {
            {0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height)},
            12, 12, 12, 12,
            NPATCH_NINE_PATCH
        };
        DrawTextureNPatch(tex, patch, dst, {0.0f, 0.0f}, 0.0f, WHITE);
    } else {
        DrawRectangleRec(dst, UI::BG_WELL);
        DrawRectangleLinesEx(dst, 2.0f, UI::SLATE_LIGHT);
    }
}

void AssetManager::DrawModalPanel(Rectangle bounds) const {
    const Texture2D& tex = GetSprite(SpriteId::PanelModal);
    Rectangle aligned = {
        std::floor(bounds.x), std::floor(bounds.y),
        std::floor(bounds.width), std::floor(bounds.height)
    };
    if (tex.id != 0) {
        NPatchInfo patch = {
            {0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height)},
            16, 16, 16, 16,
            NPATCH_NINE_PATCH
        };
        DrawTextureNPatch(tex, patch, aligned, {0.0f, 0.0f}, 0.0f, WHITE);
    } else {
        DrawRectangleRec(aligned, UI::BG_WELL);
        DrawRectangleLinesEx(aligned, 2.0f, UI::SLATE_LIGHT);
    }
}
