#include "Game.h"
#include <algorithm>
#include <cmath>
#include <random>
#include <string>
#include "AssetManager.h"
#include "RotationSystem.h"

namespace {
constexpr double CLEAR_FLASH_SECONDS = 0.45;
constexpr double CLEAR_SCORE_SECONDS = 0.85;
constexpr double DAS_SECONDS = 0.17;
constexpr double ARR_SECONDS = 0.045;
constexpr double SOFT_DROP_SECONDS = 0.045;
constexpr double LIGHTNING_SECONDS = 0.20;
constexpr double LOCK_DELAY_SECONDS = 0.50;

std::mt19937& Rng() {
    static std::mt19937 instance(std::random_device{}());
    return instance;
}
}  // namespace

Game::Game(bool enableAudio) : audioEnabled(enableAudio) {
    grid = Grid();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
    score = 0;
    gameOver = false;

    if (audioEnabled) {
        InitAudioDevice();
        music = LoadMusicStream("Sounds/crazy_chiptune.ogg");
        PlayMusicStream(music);

        rotateSound = LoadSound("Sounds/rotate.mp3");
        clearSound = LoadSound("Sounds/clear.mp3");
        clickSound = LoadSound("Sounds/menu_click.wav");
        popupSound = LoadSound("Sounds/menu_popup.ogg");
        lightningSound = LoadSound("Sounds/hard_drop_lightning.wav");
        landSound = LoadSound("Sounds/block_land.wav");
        tutorialMoveSound = LoadSound("Sounds/tutorial_move.wav");
        tutorialRotateSound = LoadSound("Sounds/tutorial_rotate.wav");
        tutorialDropSound = LoadSound("Sounds/tutorial_drop.wav");
        tutorialClearSound = LoadSound("Sounds/tutorial_clear.wav");
        tutorialRewardSound = LoadSound("Sounds/tutorial_reward.wav");
        tutorialHoldSound = LoadSound("Sounds/tutorial_hold.wav");
    }

    if (FileExists("Effects/block_lightning_sprite_sheet.png")) {
        Image sheet = LoadImage("Effects/block_lightning_sprite_sheet.png");
        if (sheet.data != nullptr) {
            ImageColorGrayscale(&sheet);
            lightningTexture = LoadTextureFromImage(sheet);
            if (lightningTexture.id != 0) {
                SetTextureFilter(lightningTexture, TEXTURE_FILTER_POINT);
            }
            UnloadImage(sheet);
        }
    }
}

Game::~Game() {
    if (lightningTexture.id != 0) UnloadTexture(lightningTexture);
    if (!audioEnabled) return;
    UnloadMusicStream(music);
    UnloadSound(rotateSound);
    UnloadSound(clearSound);
    UnloadSound(clickSound);
    UnloadSound(popupSound);
    UnloadSound(lightningSound);
    UnloadSound(landSound);
    UnloadSound(tutorialMoveSound);
    UnloadSound(tutorialRotateSound);
    UnloadSound(tutorialDropSound);
    UnloadSound(tutorialClearSound);
    UnloadSound(tutorialRewardSound);
    UnloadSound(tutorialHoldSound);
    CloseAudioDevice();
}

void Game::SetBoardPosition(int x, int y) {
    boardX = x;
    boardY = y;
}

void Game::StartNewGame(Difficulty selected) {
    tutorialMode = false;
    previewMode = false;
    previewBlockHidden = false;
    difficulty = selected;
    gameOver = false;
    Reset();
}

void Game::StartPreviewMode() {
    tutorialMode = false;
    Reset();
    gameOver = false;
    previewMode = true;
    previewBlockHidden = false;
    previewBlockIndex = 0;
    currentBlock = GetAllBlocks()[previewBlockIndex];
}

void Game::PrepareTutorial(int lesson, bool continuation) {
    int previousScore = continuation ? score : 0;
    int previousLines = continuation ? linesCleared : 0;
    int previousCombo = continuation ? combo : -1;
    bool previousBackToBack = continuation && backToBack;

    Reset();
    tutorialMode = true;
    previewMode = false;
    previewBlockHidden = false;
    difficulty = Difficulty::Easy;
    score = previousScore;
    linesCleared = previousLines;
    combo = previousCombo;
    backToBack = previousBackToBack;
    gameOver = false;
    nextBlock = OBlock();

    if (lesson == 0) {
        currentBlock = TBlock();
    } else if (lesson == 1) {
        currentBlock = TBlock();
        currentBlock.Move(17, 0);
        for (int col = 0; col < UI::GRID_COLS; ++col) {
            if (col != 4) grid.grid[19][col] = 2;
        }
        grid.grid[17][3] = 2;
    } else {
        currentBlock = IBlock();
        currentBlock.Rotate();
        currentBlock.Move(0, -1);
        int firstRow = lesson == 3 ? 16 : 19;
        for (int row = firstRow; row < UI::GRID_ROWS; ++row) {
            for (int col = 0; col < UI::GRID_COLS; ++col) {
                if (col != 4) grid.grid[row][col] = 2;
            }
        }
    }
}

void Game::AdvancePreviewBlock() {
    if (!previewMode || !previewBlockHidden) return;
    previewBlockIndex = (previewBlockIndex + 1) % 7;
    currentBlock = GetAllBlocks()[previewBlockIndex];
    previewBlockHidden = false;
    grid.Initialize();
    impactCells.clear();
    impactStartTime = -1.0;
    lightningStartTime = -1.0;
}

void Game::TogglePause() {
    if (gameOver) return;
    paused = !paused;
    if (paused) {
        pausedAt = GetTime();
        if (audioEnabled) PauseMusicStream(music);
    } else {
        if (lockStartTime >= 0.0) lockStartTime += GetTime() - pausedAt;
        if (audioEnabled && settings.music) ResumeMusicStream(music);
    }
}

void Game::SetSettings(const Settings& value) {
    settings = value;
    if (!audioEnabled) return;
    float sfx = settings.effects ? std::clamp(settings.sfxVolume, 0.0f, 1.0f) : 0.0f;
    float bgm = settings.music ? std::clamp(settings.musicVolume, 0.0f, 1.0f) : 0.0f;

    SetSoundVolume(rotateSound, sfx * 1.0f);
    SetSoundVolume(clearSound, sfx * 1.0f);
    SetSoundVolume(clickSound, sfx * 0.65f);
    SetSoundVolume(popupSound, sfx * 0.55f);
    SetSoundVolume(lightningSound, sfx * 0.75f);
    SetSoundVolume(landSound, sfx * 0.70f);
    SetSoundVolume(tutorialMoveSound, sfx * 0.65f);
    SetSoundVolume(tutorialRotateSound, sfx * 0.65f);
    SetSoundVolume(tutorialDropSound, sfx * 0.65f);
    SetSoundVolume(tutorialClearSound, sfx * 0.65f);
    SetSoundVolume(tutorialRewardSound, sfx * 0.65f);
    SetSoundVolume(tutorialHoldSound, sfx * 0.65f);
    SetMusicVolume(music, bgm * 0.75f);
}

void Game::SetMusicTrack(int track) {
    if (!audioEnabled) return;
    bool playing = IsMusicStreamPlaying(music);
    UnloadMusicStream(music);
    music = LoadMusicStream(track == 0 ? "Sounds/crazy_chiptune.ogg" : "Sounds/overworld_chiptune.ogg");
    float bgm = settings.music ? std::clamp(settings.musicVolume, 0.0f, 1.0f) : 0.0f;
    SetMusicVolume(music, bgm * 0.75f);
    if (playing) PlayMusicStream(music);
}

void Game::Click() {
    if (audioEnabled && settings.effects && settings.sfxVolume > 0.0f) PlaySound(clickSound);
}

void Game::OpenMenu() {
    if (audioEnabled && settings.effects && settings.sfxVolume > 0.0f) PlaySound(popupSound);
}

double Game::DropIntervalFor(Difficulty level, int speedLevel) {
    const double base[] = {
        UI::DROP_INTERVAL_EASY,
        UI::DROP_INTERVAL_MEDIUM,
        UI::DROP_INTERVAL_HARD
    };
    int index = std::clamp(static_cast<int>(level), 0, 2);
    int steps = std::max(0, speedLevel - 1);
    return std::max(UI::DROP_INTERVAL_MIN, base[index] * std::pow(UI::LEVEL_SPEED_FACTOR, steps));
}

double Game::GetDropInterval() const {
    return DropIntervalFor(difficulty, GetLevel());
}

Vector2 Game::GetShakeOffset() const {
    if (impactStartTime < 0.0) return {0.0f, 0.0f};
    double elapsed = GetTime() - impactStartTime;
    if (elapsed < 0.0 || elapsed >= 0.28) return {0.0f, 0.0f};
    float strength = impactStrength * static_cast<float>(1.0 - elapsed / 0.28);
    return {
        strength * static_cast<float>(std::sin(elapsed * 105.0)),
        strength * 0.6f * static_cast<float>(std::cos(elapsed * 83.0))
    };
}

void Game::CycleLightningColorMode() {
    lightningColorMode = static_cast<LightningColorMode>(
        (static_cast<int>(lightningColorMode) + 1) % 3);
}

Block Game::GetRandomBlock() {
    if (blocks.empty()) {
        blocks = GetAllBlocks();
    }
    std::uniform_int_distribution<int> dist(0, static_cast<int>(blocks.size()) - 1);
    int randomIndex = dist(Rng());
    Block block = blocks[randomIndex];
    blocks.erase(blocks.begin() + randomIndex);
    return block;
}

std::vector<Block> Game::GetAllBlocks() {
    return {LBlock(), JBlock(), IBlock(), OBlock(), SBlock(), TBlock(), ZBlock()};
}


void Game::DrawDangerZone(const AssetManager* assets) const {
    // Không hiển thị trong preview, tutorial hoặc Game Over
    if (previewMode || tutorialMode || gameOver) {
        return;
    }

    const int cellSz = grid.getCellSize();

    const int dangerRows = std::min(
        UI::DANGER_ZONE_ROWS, UI::GRID_ROWS
    );

    const int boardWidth = UI::GRID_COLS * cellSz;
    const int zoneHeight = dangerRows * cellSz;

    const bool danger = grid.IsInDangerZone();

    Rectangle dangerArea = {
        static_cast<float>(boardX),
        static_cast<float>(boardY),
        static_cast<float>(boardWidth),
        static_cast<float>(zoneHeight)
    };

    // Trạng thái bình thường: vẽ đường phân cách mờ
    if (!danger) {
        for (int x = 0; x < boardWidth; x += 12) {
            DrawRectangle(
                boardX + x,
                boardY + zoneHeight - 2,
                std::min(6, boardWidth - x),
                2,
                Fade(UI::SLATE_LIGHT, 0.35f)
            );
        }

        return;
    }

    // Trạng thái nguy hiểm: phủ màu đỏ lên vùng cảnh báo
    DrawRectangleRec(
        dangerArea,
        Fade(UI::ACCENT_RED, 0.20f)
    );

    // Vẽ đường viền màu đỏ
    DrawRectangleLinesEx(
        dangerArea,
        2.0f,
        UI::ACCENT_RED
    );

    // Nội dung cảnh báo
    const char* warning = "DANGER ZONE";

    Font font = (assets != nullptr)
        ? assets->GetFont()
        : GetFontDefault();

    const float fontSize = 12.0f;
    const float spacing = UI::FONT_SPACING;

    Vector2 textSize = MeasureTextEx(
        font, warning, fontSize, spacing
    );

    Vector2 textPosition = {
        boardX + (boardWidth - textSize.x) / 2.0f,
        static_cast<float>(boardY) - 26.0f
    };

    DrawTextEx(
        font,
        warning,
        textPosition,
        fontSize,
        spacing,
        UI::ACCENT_RED
    );
}



void Game::Draw(const AssetManager* assets) {
    int cellSz = grid.getCellSize();
    if (assets != nullptr) {
        assets->DrawBoardFrame(boardX, boardY, UI::GRID_COLS * cellSz, UI::GRID_ROWS * cellSz);
    }

    BeginScissorMode(boardX, boardY, UI::GRID_COLS * cellSz, UI::GRID_ROWS * cellSz);
    grid.Draw(boardX, boardY, assets);

    // Ghost Piece rendered with dashed pixel sprite matching Sheet 1 GHOST PIECES
    if (!gameOver && !previewBlockHidden) {
        Block ghost = currentBlock;
        while (true) {
            ghost.Move(1, 0);
            if (!BlockFits(ghost)) {
                ghost.Move(-1, 0);
                break;
            }
        }
        for (const Position& tile : ghost.GetCellPosition()) {
            float gx = static_cast<float>(boardX + tile.col * cellSz);
            float gy = static_cast<float>(boardY + tile.row * cellSz);
            if (assets != nullptr) {
                assets->DrawGhostTile(currentBlock.id, gx, gy, static_cast<float>(cellSz));
            } else {
                Color ghostOutline = GetCellColors()[std::clamp(currentBlock.id, 1, 7)];
                DrawRectangleLinesEx({gx + 1.0f, gy + 1.0f, static_cast<float>(cellSz - 2), static_cast<float>(cellSz - 2)},
                                     2.0f, Fade(ghostOutline, 0.72f));
            }
        }
    }

    if (!previewBlockHidden) {
        currentBlock.Draw(boardX, boardY, assets);
    }

    // Original Hard Drop lightning bolt effect (Effects/block_lightning_sprite_sheet.png)
    if (lightningTexture.id != 0 && lightningStartTime >= 0.0 &&
        lightningEndRow > lightningStartRow) {
        double elapsed = GetTime() - lightningStartTime;
        if (elapsed >= 0.0 && elapsed < LIGHTNING_SECONDS) {
            float progress = static_cast<float>(elapsed / LIGHTNING_SECONDS);
            float top = static_cast<float>(boardY + lightningStartRow * cellSz);
            float bottom = static_cast<float>(boardY + (lightningEndRow + 1) * cellSz);
            float travel = bottom - top;
            float height = std::min(250.0f, std::max(100.0f, travel * 0.48f));
            float head = top + progress * travel;
            float left = static_cast<float>(boardX) + (lightningCenterCol + 0.5f) * cellSz - 63.0f;
            Rectangle source = {static_cast<float>((lightningBlockId % 4) * 362), 0.0f, 362.0f, 740.0f};
            Rectangle destination = {left, head - height, 126.0f, height};
            Color tint = lightningColorMode == LightningColorMode::White ? WHITE :
                         lightningColorMode == LightningColorMode::Gray ? LIGHTGRAY :
                         GetCellColors()[lightningBlockId];
            tint.a = static_cast<unsigned char>(255.0f * (1.0f - progress * progress));
            BeginBlendMode(BLEND_ADDITIVE);
            DrawTexturePro(lightningTexture, source, destination, {0.0f, 0.0f}, 0.0f, tint);
            EndBlendMode();
        }
    }

    // Original row-clear white flash
    if (clearEffectStartTime >= 0.0) {
        double elapsed = GetTime() - clearEffectStartTime;
        if (elapsed >= 0.0 && elapsed < CLEAR_FLASH_SECONDS) {
            float alpha = static_cast<float>(0.65 * (1.0 - elapsed / CLEAR_FLASH_SECONDS));
            for (int row : clearEffectRows) {
                DrawRectangle(boardX, boardY + row * cellSz,
                              UI::GRID_COLS * cellSz, cellSz, Fade(WHITE, alpha));
            }
        }
    }

    // Original landing & row-clear electric spark impact flash
    if (impactStartTime >= 0.0) {
        double elapsed = GetTime() - impactStartTime;
        if (elapsed >= 0.0 && elapsed < 0.24) {
            float fade = static_cast<float>(1.0 - elapsed / 0.24);
            Color flash = elapsed < 0.07 ? ColorBrightness(impactColor, 0.5f) : impactColor;
            for (const Position& tile : impactCells) {
                if (tile.row < 0 || tile.row >= UI::GRID_ROWS || tile.col < 0 || tile.col >= UI::GRID_COLS) {
                    continue;
                }
                float x = static_cast<float>(boardX + tile.col * cellSz);
                float y = static_cast<float>(boardY + tile.row * cellSz);
                float size = static_cast<float>(cellSz);
                DrawRectangleRec({x, y, size - 1.0f, size - 1.0f}, Fade(flash, 0.48f * fade));
                DrawRectangleLinesEx({x + 1.0f, y + 1.0f, size - 3.0f, size - 3.0f},
                                     3.0f, Fade(impactColor, fade));
                DrawLineEx({x + size * 0.15f, y - 5.0f}, {x + size * 0.55f, y + size * 0.3f},
                           3.0f, Fade(impactColor, fade));
                DrawLineEx({x + size * 0.55f, y + size * 0.3f},
                           {x + size * 0.4f, y + size + 5.0f}, 3.0f, Fade(flash, fade));
            }
        }
    }

    // Original smoothly fading score notice
    if (clearEffectStartTime >= 0.0 && !previewMode) {
        double elapsed = GetTime() - clearEffectStartTime;
        if (elapsed < CLEAR_SCORE_SECONDS) {
            float fade = static_cast<float>(1.0 - elapsed / CLEAR_SCORE_SECONDS);
            Rectangle notice = {
                static_cast<float>(boardX + 24),
                static_cast<float>(boardY + 238),
                static_cast<float>(UI::BOARD_WIDTH - 48),
                84.0f
            };
            DrawRectangleRec(notice, Fade(UI::BG_DEEP, 0.84f * fade));
            DrawRectangleLinesEx(notice, 2.0f, Fade(UI::SLATE_LIGHT, 0.75f * fade));
            std::string points = "+" + std::to_string(clearEffectPoints);
            if (assets != nullptr) {
                const Font& f = assets->GetFont();
                Vector2 pw = MeasureTextEx(f, points.c_str(), UI::FONT_HEADING, UI::FONT_SPACING);
                DrawTextEx(f, points.c_str(),
                           {boardX + (UI::BOARD_WIDTH - pw.x) * 0.5f, notice.y + 18.0f},
                           UI::FONT_HEADING, UI::FONT_SPACING, Fade(WHITE, fade));
                if (!clearEffectLabel.empty()) {
                    Vector2 lw = MeasureTextEx(f, clearEffectLabel.c_str(), UI::FONT_SMALL, UI::FONT_SPACING);
                    DrawTextEx(f, clearEffectLabel.c_str(),
                               {boardX + (UI::BOARD_WIDTH - lw.x) * 0.5f, notice.y + 52.0f},
                               UI::FONT_SMALL, UI::FONT_SPACING, Fade(GOLD, fade));
                }
            }
        } else {
            clearEffectRows.clear();
            clearEffectStartTime = -1.0;
        }
    }

    EndScissorMode();
    DrawDangerZone(assets);
}

bool Game::IsActionDown(Action action, int fallbackWasdKey) const {
    if (controls) return controls->IsDown(action);
    if (IsKeyDown(settings.keys[static_cast<int>(action)])) return true;
    if (fallbackWasdKey != 0 && !settings.IsKeyBound(fallbackWasdKey) && IsKeyDown(fallbackWasdKey)) {
        return true;
    }
    return false;
}

bool Game::IsActionPressed(Action action, int fallbackWasdKey) const {
    if (controls) return controls->IsPressed(action);
    if (IsKeyPressed(settings.keys[static_cast<int>(action)])) return true;
    if (fallbackWasdKey != 0 && !settings.IsKeyBound(fallbackWasdKey) && IsKeyPressed(fallbackWasdKey)) {
        return true;
    }
    return false;
}

void Game::HandleInput() {
    holdActivated = false;
    hardDropActivated = false;
    if (paused || gameOver) {
        repeatDirection = 0;
        nextSoftDropRepeat = 0.0;
        return;
    }

    if (IsActionPressed(Action::Hold)) {
        if (HoldBlock()) return;
    }
    if (IsActionPressed(Action::Drop)) {
        HardDrop();
        hardDropActivated = true;
        return;
    }

    double now = GetTime();
    bool left = IsActionDown(Action::Left, KEY_A);
    bool right = IsActionDown(Action::Right, KEY_D);
    int direction = left == right ? 0 : left ? -1 : 1;

    if (direction != repeatDirection) {
        repeatDirection = direction;
        nextHorizontalRepeat = now + DAS_SECONDS;
        if (direction == -1) MoveBlockLeft();
        if (direction == 1) MoveBlockRight();
    } else if (direction != 0 && now >= nextHorizontalRepeat) {
        if (direction == -1) MoveBlockLeft();
        else MoveBlockRight();
        nextHorizontalRepeat = now + ARR_SECONDS;
    }

    if (IsActionPressed(Action::Rotate, KEY_W)) RotateBlock(true);
    if (IsActionPressed(Action::RotateLeft)) RotateBlock(false);

    bool down = IsActionDown(Action::Down, KEY_S);
    if (!down) {
        nextSoftDropRepeat = 0.0;
    } else if (nextSoftDropRepeat == 0.0 || now >= nextSoftDropRepeat) {
        if (MoveBlockDown()) UpdateScore(0, 1);
        nextSoftDropRepeat = now + SOFT_DROP_SECONDS;
    }
}

bool Game::HoldBlock() {
    if (gameOver || paused || !canHold) return false;
    if (hasHold) {
        Block previous = heldBlock;
        heldBlock = GetAllBlocks()[currentBlock.id - 1];
        currentBlock = previous;
    } else {
        heldBlock = GetAllBlocks()[currentBlock.id - 1];
        hasHold = true;
        currentBlock = nextBlock;
        nextBlock = GetRandomBlock();
    }
    canHold = false;
    holdActivated = true;
    ++pieceCount;
    repeatDirection = 0;
    nextSoftDropRepeat = 0.0;
    if (!BlockFits()) gameOver = true;
    lockStartTime = -1.0;
    lockResets = 0;
    lastActionWasRotation = false;
    if (tutorialMode && settings.effects) PlaySound(tutorialHoldSound);
    return true;
}

void Game::MoveBlockLeft() {
    if (!gameOver && !paused) {
        currentBlock.Move(0, -1);
        if (IsBlockOutSide() || !BlockFits()) {
            currentBlock.Move(0, 1);
        } else {
            lastActionWasRotation = false;
            OnSuccessfulMove();
            if (tutorialMode && settings.effects) PlaySound(tutorialMoveSound);
        }
    }
}

void Game::MoveBlockRight() {
    if (!gameOver && !paused) {
        currentBlock.Move(0, 1);
        if (IsBlockOutSide() || !BlockFits()) {
            currentBlock.Move(0, -1);
        } else {
            lastActionWasRotation = false;
            OnSuccessfulMove();
            if (tutorialMode && settings.effects) PlaySound(tutorialMoveSound);
        }
    }
}

bool Game::MoveBlockDown() {
    if (gameOver || paused) return false;

    currentBlock.Move(1, 0);
    if (IsBlockOutSide() || !BlockFits()) {
        currentBlock.Move(-1, 0);
        if (lockStartTime < 0.0) lockStartTime = GetTime();
        return false;
    }
    lockStartTime = -1.0;
    lockResets = 0;
    lastActionWasRotation = false;
    return true;
}

bool Game::IsGrounded() {
    currentBlock.Move(1, 0);
    bool grounded = !BlockFits();
    currentBlock.Move(-1, 0);
    return grounded;
}

void Game::OnSuccessfulMove() {
    if (!IsGrounded()) {
        lockStartTime = -1.0;
        return;
    }
    if (lockStartTime >= 0.0 && lockResets < 15) {
        lockStartTime = GetTime();
        ++lockResets;
    }
}

void Game::UpdateLockDelay() {
    if (gameOver || paused || previewMode) return;
    if (!IsGrounded()) {
        lockStartTime = -1.0;
        return;
    }
    if (lockStartTime < 0.0) lockStartTime = GetTime();
    if (GetTime() - lockStartTime >= LOCK_DELAY_SECONDS) LockBlock();
}

void Game::HardDrop() {
    if (gameOver || paused || previewBlockHidden) return;

    std::vector<Position> departure = currentBlock.GetCellPosition();
    int droppedBlockId = currentBlock.id;
    int rowsDropped = 0;
    while (true) {
        currentBlock.Move(1, 0);
        if (IsBlockOutSide() || !BlockFits()) {
            currentBlock.Move(-1, 0);
            break;
        }
        ++rowsDropped;
    }
    if (!previewMode) score += 2 * rowsDropped;
    if (rowsDropped > 0) lastActionWasRotation = false;

    lightningStartTime = rowsDropped > 0 ? GetTime() : -1.0;
    lightningBlockId = droppedBlockId;
    lightningStartRow = UI::GRID_ROWS;
    lightningEndRow = -1;
    float columnSum = 0.0f;
    for (const Position& tile : departure) {
        lightningStartRow = std::min(lightningStartRow, tile.row);
        lightningEndRow = std::max(lightningEndRow, tile.row + rowsDropped);
        columnSum += static_cast<float>(tile.col);
    }
    lightningCenterCol = columnSum / static_cast<float>(departure.size());

    impactStartTime = GetTime();
    impactStrength = 3.0f;
    impactCells = currentBlock.GetCellPosition();
    impactColor = GetCellColors()[droppedBlockId];

    if (settings.effects) {
        if (tutorialMode) PlaySound(tutorialDropSound);
        if (rowsDropped > 0) PlaySound(lightningSound);
        PlaySound(landSound);
    }
    if (previewMode) {
        previewBlockHidden = true;
    } else {
        LockBlock(true);
        if (tutorialMode) previewBlockHidden = true;
    }
}

bool Game::IsBlockOutSide() {
    std::vector<Position> tiles = currentBlock.GetCellPosition();
    for (const Position& item : tiles) {
        // Cho phép nhô lên trên đỉnh (row < 0) giống Grid::CanPlace,
        // để khối I dựng đứng vừa sinh vẫn dịch trái/phải được.
        if (item.col < 0 || item.col >= UI::GRID_COLS || item.row >= UI::GRID_ROWS) return true;
    }
    return false;
}

void Game::RotateBlock(bool clockwise) {
    if (gameOver || paused) return;
    if (!RotationSystem::TryRotate(currentBlock, grid, clockwise)) return;

    lastActionWasRotation = true;
    if (settings.effects) {
        PlaySound(tutorialMode ? tutorialRotateSound : rotateSound);
    }
    OnSuccessfulMove();
}

void Game::LockBlock(bool hardDropped) {
    lockStartTime = -1.0;
    lockResets = 0;
    bool tSpin = IsTSpin();
    std::vector<Position> tiles = currentBlock.GetCellPosition();

    if (!hardDropped) {
        if (settings.effects) PlaySound(landSound);
        impactStartTime = GetTime();
        impactStrength = 1.5f;
        impactCells = tiles;
        impactColor = GetCellColors()[currentBlock.id];
    }

    for (const Position& item : tiles) {
        if (item.row < 0) {
            gameOver = true;
            return;
        }
    }
    for (const Position& item : tiles) {
        grid.grid[item.row][item.col] = currentBlock.id;
    }

    std::vector<int> clearedRows;
    int lineClear = grid.ClearFullRows(&clearedRows);
    int previousScore = score;
    AwardLockScore(lineClear, tSpin);

    if (lineClear > 0) {
        impactStartTime = GetTime();
        impactStrength = static_cast<float>(4 + 2 * lineClear);
        impactColor = GetCellColors()[currentBlock.id];
        impactCells.clear();
        for (int row : clearedRows) {
            for (int col = 0; col < UI::GRID_COLS; ++col) {
                impactCells.push_back({row, col});
            }
        }
        linesCleared += lineClear;
        clearEffectRows = clearedRows;
        clearEffectPoints = score - previousScore;
        clearEffectStartTime = GetTime();
        if (settings.effects) PlaySound(tutorialMode ? tutorialClearSound : clearSound);
    } else if (tSpin) {
        clearEffectRows.clear();
        clearEffectPoints = score - previousScore;
        clearEffectStartTime = GetTime();
    }

    ApplyGarbageAttack(lineClear, tSpin);
    if (gameOver) return;

    lastActionWasRotation = false;
    currentBlock = nextBlock;
    canHold = true;
    ++pieceCount;

    if (!BlockFits()) {
        gameOver = true;
        while (!BlockFits()) {
            currentBlock.Move(-1, 0);
        }
        return;
    }
    nextBlock = GetRandomBlock();
}

bool Game::BlockFits() {
    return BlockFits(currentBlock);
}

bool Game::BlockFits(const Block& block) {
    return grid.CanPlace(block);
}

void Game::ReceiveGarbage(int lines) {
    if (lines > 0) pendingGarbage += lines;
}

int Game::TakeOutgoingGarbage() {
    int lines = outgoingGarbage;
    outgoingGarbage = 0;
    return lines;
}

void Game::ApplyGarbageAttack(int cleared, bool tSpin) {
    if (cleared > 0) {
        // Xóa 2/3/4 hàng gửi 1/2/4 hàng rác; T-Spin gửi 2 hàng cho mỗi hàng xóa.
        // Lượt tấn công trước hết dùng để hủy rác đang chờ của chính mình.
        static const int attackTable[] = {0, 0, 1, 2, 4};
        int attack = tSpin ? 2 * cleared : attackTable[std::clamp(cleared, 0, 4)];
        int cancelled = std::min(attack, pendingGarbage);
        pendingGarbage -= cancelled;
        outgoingGarbage += attack - cancelled;
        return;
    }
    if (pendingGarbage <= 0) return;

    std::uniform_int_distribution<int> holeDist(0, UI::GRID_COLS - 1);
    bool fits = grid.AddGarbageRows(pendingGarbage, holeDist(Rng()));
    pendingGarbage = 0;
    if (!fits) gameOver = true;
}

void Game::Reset() {
    paused = false;
    hasHold = false;
    canHold = true;
    linesCleared = 0;
    repeatDirection = 0;
    nextSoftDropRepeat = 0.0;
    lockStartTime = -1.0;
    lockResets = 0;
    lastActionWasRotation = false;
    combo = -1;
    backToBack = false;
    clearEffectRows.clear();
    clearEffectStartTime = -1.0;
    clearEffectPoints = 0;
    clearEffectLabel.clear();
    impactStartTime = -1.0;
    impactStrength = 0.0f;
    impactCells.clear();
    lightningStartTime = -1.0;
    pendingGarbage = 0;
    outgoingGarbage = 0;
    ++pieceCount;
    grid.Initialize();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
    score = 0;
}

void Game::UpdateScore(int lineClear, int moveBlockDown) {
    if (lineClear > 0) AwardLockScore(lineClear, false);
    score += moveBlockDown;
}

bool Game::IsTSpin() const {
    if (currentBlock.id != 6 || !lastActionWasRotation) return false;
    Position center = currentBlock.RotationCenter();
    int occupied = 0;
    for (int rOff : {-1, 1}) {
        for (int cOff : {-1, 1}) {
            int row = center.row + rOff;
            int col = center.col + cOff;
            if (row < 0 || row >= UI::GRID_ROWS || col < 0 || col >= UI::GRID_COLS || grid.grid[row][col] != 0) {
                ++occupied;
            }
        }
    }
    return occupied >= 3;
}

void Game::AwardLockScore(int cleared, bool tSpin) {
    static const int normal[] = {0, 100, 300, 500, 800};
    static const int spin[] = {400, 800, 1200, 1600};
    int base = tSpin ? spin[std::clamp(cleared, 0, 3)] : normal[std::clamp(cleared, 0, 4)];
    bool difficult = cleared == 4 || (tSpin && cleared > 0);
    bool continuedBackToBack = difficult && backToBack;
    int bonus = 0;
    if (cleared > 0) {
        ++combo;
        bonus += 50 * combo;
        if (continuedBackToBack) bonus += base / 2;
        backToBack = difficult;
    } else {
        combo = -1;
    }
    score += base + bonus;

    if (tutorialMode && (cleared > 0 || tSpin) && settings.effects) {
        PlaySound(tutorialRewardSound);
    }

    clearEffectLabel.clear();
    if (tSpin) clearEffectLabel = "T-SPIN";
    else if (cleared == 4) clearEffectLabel = "TETRIS";
    if (continuedBackToBack) clearEffectLabel += " B2B";
    if (combo > 0) clearEffectLabel += " COMBO X" + std::to_string(combo + 1);
}
