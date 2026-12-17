#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <random>
#include <string>
#include <algorithm>
#include <cmath>

const int GRID_X = 11;   // lề trái của lưới
const int GRID_Y = 11;   // lề trên của lưới
constexpr double CLEAR_FLASH_SECONDS = 0.45;
constexpr double CLEAR_SCORE_SECONDS = 0.85;
constexpr double DAS_SECONDS = 0.17;
constexpr double ARR_SECONDS = 0.045;
constexpr double SOFT_DROP_SECONDS = 0.045;
constexpr double LIGHTNING_SECONDS = 0.20;
constexpr double LOCK_DELAY_SECONDS = 0.5;

using namespace std;

static mt19937 rng(random_device{}()); //ham random

Game::Game()
{
    grid = Grid();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock(); 
    nextBlock = GetRandomBlock();
    score =0;
    gameOver =false;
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
    Image sheet = LoadImage("Effects/block_lightning_sprite_sheet.png");
    if (sheet.data)
    {
        ImageColorGrayscale(&sheet);
        lightningTexture = LoadTextureFromImage(sheet);
        UnloadImage(sheet);
    }

}

Game::~Game(){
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
    if (lightningTexture.id != 0) UnloadTexture(lightningTexture);
    CloseAudioDevice();
}

void Game::StartNewGame(Difficulty selected)
{
    tutorialMode = false;
    previewMode = false;
    previewBlockHidden = false;
    difficulty = selected;
    gameOver = false;
    Reset();
}

void Game::StartPreviewMode()
{
    tutorialMode = false;
    Reset();
    gameOver = false;
    previewMode = true;
    previewBlockHidden = false;
    previewBlockIndex = 0;
    currentBlock = GetAllBlocks()[previewBlockIndex];
}

void Game::PrepareTutorial(int lesson, bool continuation)
{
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
        for (int col = 0; col < 10; ++col)
            if (col != 4) grid.grid[19][col] = 2;
        grid.grid[17][3] = 2;
    } else {
        currentBlock = IBlock();
        currentBlock.Rotate();
        currentBlock.Move(0, -1);
        int firstRow = lesson == 3 ? 16 : 19;
        for (int row = firstRow; row < 20; ++row)
            for (int col = 0; col < 10; ++col)
                if (col != 4) grid.grid[row][col] = 2;
    }
}

void Game::AdvancePreviewBlock()
{
    if (!previewMode || !previewBlockHidden) return;
    previewBlockIndex = (previewBlockIndex + 1) % 7;
    currentBlock = GetAllBlocks()[previewBlockIndex];
    previewBlockHidden = false;
    grid.Initialize();
    impactCells.clear();
    impactStartTime = -1.0;
    lightningStartTime = -1.0;
}

void Game::TogglePause()
{
    if (gameOver) return;
    paused = !paused;
    if (paused) { pausedAt = GetTime(); PauseMusicStream(music); }
    else { if (lockStartTime >= 0) lockStartTime += GetTime() - pausedAt; if (settings.music) ResumeMusicStream(music); }
}

void Game::SetSettings(const Settings& value)
{
    settings = value;
    SetSoundVolume(rotateSound, settings.effects ? 1.0f : 0.0f);
    SetSoundVolume(clearSound, settings.effects ? 1.0f : 0.0f);
    SetSoundVolume(clickSound, settings.effects ? 0.65f : 0.0f);
    SetSoundVolume(popupSound, settings.effects ? 0.55f : 0.0f);
    SetSoundVolume(lightningSound, settings.effects ? 0.75f : 0.0f);
    SetSoundVolume(landSound, settings.effects ? 0.7f : 0.0f);
    SetSoundVolume(tutorialMoveSound, settings.effects ? 0.65f : 0.0f);
    SetSoundVolume(tutorialRotateSound, settings.effects ? 0.65f : 0.0f);
    SetSoundVolume(tutorialDropSound, settings.effects ? 0.65f : 0.0f);
    SetSoundVolume(tutorialClearSound, settings.effects ? 0.65f : 0.0f);
    SetSoundVolume(tutorialRewardSound, settings.effects ? 0.65f : 0.0f);
    SetSoundVolume(tutorialHoldSound, settings.effects ? 0.65f : 0.0f);
    SetMusicVolume(music, settings.music ? 0.55f : 0.0f);
}

void Game::SetMusicTrack(int track)
{
    bool playing = IsMusicStreamPlaying(music);
    UnloadMusicStream(music);
    music = LoadMusicStream(track == 0 ? "Sounds/crazy_chiptune.ogg" : "Sounds/overworld_chiptune.ogg");
    SetMusicVolume(music, settings.music ? 0.55f : 0.0f);
    if (playing) PlayMusicStream(music);
}

void Game::Click() { if (settings.effects) PlaySound(clickSound); }
void Game::OpenMenu() { if (settings.effects) PlaySound(popupSound); }

double Game::GetDropInterval() const
{
    const double base[] = {0.7, 0.5, 0.3};
    int index = std::clamp(static_cast<int>(difficulty), 0, 2);
    return std::max(0.08, base[index] * std::pow(0.85, GetLevel() - 1));
}

Vector2 Game::GetShakeOffset() const
{
    if (impactStartTime < 0.0) return {0, 0};
    double elapsed = GetTime() - impactStartTime;
    if (elapsed < 0.0 || elapsed >= 0.28) return {0, 0};
    float strength = impactStrength * static_cast<float>(1.0 - elapsed / 0.28);
    return {strength * static_cast<float>(std::sin(elapsed * 105.0)),
            strength * 0.6f * static_cast<float>(std::cos(elapsed * 83.0))};
}

void Game::CycleLightningColorMode()
{
    lightningColorMode = static_cast<LightningColorMode>(
        (static_cast<int>(lightningColorMode) + 1) % 3);
}

Block Game::GetRandomBlock(){
    if(blocks.empty()){
        blocks = GetAllBlocks();
    }
    uniform_int_distribution<int> dist(0, blocks.size() - 1);
    int randomIndex = dist(rng);
    Block block = blocks[randomIndex];
    blocks.erase(blocks.begin() + randomIndex);
    return block;
}

vector<Block> Game::GetAllBlocks(){
    return  {LBlock(), JBlock(), IBlock(), OBlock(), SBlock(), TBlock(), ZBlock()};
}

void Game::Draw()
{
    BeginScissorMode(GRID_X,GRID_Y,10*grid.getCellSize(),20*grid.getCellSize());  // niêm phong không cho vẽ ra ngoài viền trò chơi 
    grid.Draw();
    if (!gameOver && !previewBlockHidden)
    {
        Block ghost = currentBlock;
        while (true)
        {
            ghost.Move(1, 0);
            if (!BlockFits(ghost)) { ghost.Move(-1, 0); break; }
        }
        for (Position tile : ghost.GetCellPosition())
            DrawRectangleLinesEx({float(GRID_X + tile.col * grid.getCellSize()),
                                  float(GRID_Y + tile.row * grid.getCellSize()),
                                  float(grid.getCellSize() - 1), float(grid.getCellSize() - 1)},
                                 2, Fade(WHITE, 0.55f));
    }
    if (!previewBlockHidden) currentBlock.Draw(11,11);
    if (lightningTexture.id != 0 && lightningStartTime >= 0.0 &&
        lightningEndRow > lightningStartRow)
    {
        double elapsed = GetTime() - lightningStartTime;
        if (elapsed >= 0.0 && elapsed < LIGHTNING_SECONDS)
        {
            float progress = static_cast<float>(elapsed / LIGHTNING_SECONDS);
            float top = GRID_Y + lightningStartRow * grid.getCellSize();
            float bottom = GRID_Y + (lightningEndRow + 1) * grid.getCellSize();
            float travel = bottom - top;
            float height = std::min(250.0f, std::max(100.0f, travel * 0.48f));
            float head = top + progress * travel;
            float left = GRID_X + (lightningCenterCol + 0.5f) * grid.getCellSize() - 63;
            Rectangle source = {float((lightningBlockId % 4) * 362), 0, 362, 740};
            Rectangle destination = {left, head - height, 126, height};
            Color tint = lightningColorMode == LightningColorMode::White ? WHITE :
                         lightningColorMode == LightningColorMode::Gray ? LIGHTGRAY :
                         GetCellColors()[lightningBlockId];
            tint.a = static_cast<unsigned char>(255 * (1.0f - progress * progress));
            BeginBlendMode(BLEND_ADDITIVE);
            DrawTexturePro(lightningTexture, source, destination, {0, 0}, 0, tint);
            EndBlendMode();
        }
    }
    if (clearEffectStartTime >= 0.0)
    {
        double elapsed = GetTime() - clearEffectStartTime;
        if (elapsed < CLEAR_FLASH_SECONDS)
        {
            float alpha = static_cast<float>(0.65 * (1.0 - elapsed / CLEAR_FLASH_SECONDS));
            for (int row : clearEffectRows)
                DrawRectangle(GRID_X, GRID_Y + row * grid.getCellSize(),
                              10 * grid.getCellSize(), grid.getCellSize(), Fade(WHITE, alpha));
        }
    }
    if (impactStartTime >= 0.0)
    {
        double elapsed = GetTime() - impactStartTime;
        if (elapsed >= 0.0 && elapsed < 0.24)
        {
            float fade = static_cast<float>(1.0 - elapsed / 0.24);
            Color flash = elapsed < 0.07 ? ColorBrightness(impactColor, 0.5f) : impactColor;
            for (Position tile : impactCells)
            {
                if (tile.row < 0 || tile.row >= 20 || tile.col < 0 || tile.col >= 10) continue;
                float x = float(GRID_X + tile.col * grid.getCellSize());
                float y = float(GRID_Y + tile.row * grid.getCellSize());
                float size = float(grid.getCellSize());
                DrawRectangleRec({x, y, size - 1, size - 1}, Fade(flash, 0.48f * fade));
                DrawRectangleLinesEx({x + 1, y + 1, size - 3, size - 3}, 3,
                                     Fade(impactColor, fade));
                DrawLineEx({x + size * 0.15f, y - 5}, {x + size * 0.55f, y + size * 0.3f},
                           3, Fade(impactColor, fade));
                DrawLineEx({x + size * 0.55f, y + size * 0.3f},
                           {x + size * 0.4f, y + size + 5}, 3, Fade(flash, fade));
            }
        }
    }
    if (clearEffectStartTime >= 0.0 && !previewMode)
    {
        double elapsed = GetTime() - clearEffectStartTime;
        if (elapsed < CLEAR_SCORE_SECONDS)
        {
            float fade = static_cast<float>(1.0 - elapsed / CLEAR_SCORE_SECONDS);
            Rectangle notice = {GRID_X + 24.0f, GRID_Y + 238.0f, 252.0f, 89.0f};
            DrawRectangleRounded(notice, 0.18f, 6, Fade(darkBlue, 0.84f * fade));
            string points = "+" + to_string(clearEffectPoints);
            int pointsWidth = MeasureText(points.c_str(), 32);
            DrawText(points.c_str(), GRID_X + (300 - pointsWidth) / 2,
                     GRID_Y + 251, 32, Fade(WHITE, fade));
            if (!clearEffectLabel.empty())
            {
                int labelWidth = MeasureText(clearEffectLabel.c_str(), 19);
                DrawText(clearEffectLabel.c_str(), GRID_X + (300 - labelWidth) / 2,
                         GRID_Y + 291, 19, Fade(GOLD, fade));
            }
        }
        else
        {
            clearEffectRows.clear();
            clearEffectStartTime = -1.0;
        }
    }
    EndScissorMode(); // hàm End của niêm phng 

    if (!previewMode && !tutorialMode)
    {
        if(nextBlock.id==3) nextBlock.Draw(255,290);
        else if(nextBlock.id==4) nextBlock.Draw(255,280);
        else nextBlock.Draw(270,270);
    }

    if (hasHold && !previewMode && !tutorialMode)
    {
        Block preview = heldBlock;
        int previewX = preview.id == 3 ? 445 : preview.id == 4 ? 445 : 460;
        int previewY = preview.id == 4 ? 100 : 110;
        preview.Draw(previewX, previewY);
    }

}

void Game::HandleInput(){
    holdActivated = false;
    if (paused || gameOver)
    {
        repeatDirection = 0;
        nextSoftDropRepeat = 0;
        return;
    }
    if (IsKeyPressed(settings.keys[static_cast<int>(Action::Hold)]))
    {
        if (HoldBlock()) return;
    }
    if (IsKeyPressed(settings.keys[static_cast<int>(Action::Drop)]))
    {
        HardDrop();
        return;
    }
    double now = GetTime();
    bool left = IsKeyDown(settings.keys[static_cast<int>(Action::Left)]);
    bool right = IsKeyDown(settings.keys[static_cast<int>(Action::Right)]);
    int direction = left == right ? 0 : left ? -1 : 1;
    if (direction != repeatDirection)
    {
        repeatDirection = direction;
        nextHorizontalRepeat = now + DAS_SECONDS;
        if (direction == -1) MoveBlockLeft();
        if (direction == 1) MoveBlockRight();
    }
    else if (direction != 0 && now >= nextHorizontalRepeat)
    {
        if (direction == -1) MoveBlockLeft();
        else MoveBlockRight();
        nextHorizontalRepeat = now + ARR_SECONDS;
    }
    if (IsKeyPressed(settings.keys[static_cast<int>(Action::Rotate)])) RotateBlock(true);
    if (IsKeyPressed(settings.keys[static_cast<int>(Action::RotateLeft)])) RotateBlock(false);
    bool down = IsKeyDown(settings.keys[static_cast<int>(Action::Down)]);
    if (!down) nextSoftDropRepeat = 0;
    else if (nextSoftDropRepeat == 0 || now >= nextSoftDropRepeat)
    {
        if (MoveBlockDown()) UpdateScore(0, 1);
        nextSoftDropRepeat = now + SOFT_DROP_SECONDS;
    }
}

bool Game::HoldBlock()
{
    if (gameOver || paused || !canHold) return false;
    if (hasHold)
    {
        Block previous = heldBlock;
        heldBlock = GetAllBlocks()[currentBlock.id - 1];
        currentBlock = previous;
    }
    else
    {
        heldBlock = GetAllBlocks()[currentBlock.id - 1];
        hasHold = true;
        currentBlock = nextBlock;
        nextBlock = GetRandomBlock();
    }
    canHold = false;
    holdActivated = true;
    repeatDirection = 0;
    nextSoftDropRepeat = 0;
    if (!BlockFits()) gameOver = true;
    lockStartTime = -1.0; lockResets = 0;
    lastActionWasRotation = false;
    if (tutorialMode && settings.effects) PlaySound(tutorialHoldSound);
    return true;
}

void Game::MoveBlockLeft()
{
     if (!gameOver && !paused)
    {
        currentBlock.Move(0, -1);
        if (IsBlockOutSide() || BlockFits() == false)
        {
            currentBlock.Move(0, 1);
        }
        else { lastActionWasRotation = false; OnSuccessfulMove(); if (tutorialMode && settings.effects) PlaySound(tutorialMoveSound); }
    }
}
void Game::MoveBlockRight()
{
   if (!gameOver && !paused)
    {
        currentBlock.Move(0, 1);
        if (IsBlockOutSide() || BlockFits() == false)
        {
            currentBlock.Move(0, -1);
        }
        else { lastActionWasRotation = false; OnSuccessfulMove(); if (tutorialMode && settings.effects) PlaySound(tutorialMoveSound); }
    }
}
bool Game::MoveBlockDown()
{
    if (gameOver || paused) return false;

    currentBlock.Move(1, 0);
    if (IsBlockOutSide() || BlockFits() == false)
    {
        currentBlock.Move(-1, 0);
        if (lockStartTime < 0) lockStartTime = GetTime();
        return false;
    }
    lockStartTime = -1.0;
    lockResets = 0;
    lastActionWasRotation = false;
    return true;
}

bool Game::IsGrounded()
{
    currentBlock.Move(1, 0);
    bool grounded = !BlockFits();
    currentBlock.Move(-1, 0);
    return grounded;
}

void Game::OnSuccessfulMove()
{
    if (!IsGrounded()) { lockStartTime = -1.0; return; }
    if (lockStartTime >= 0 && lockResets < 15) { lockStartTime = GetTime(); ++lockResets; }
}

void Game::UpdateLockDelay()
{
    if (gameOver || paused || previewMode) return;
    if (!IsGrounded()) { lockStartTime = -1.0; return; }
    if (lockStartTime < 0) lockStartTime = GetTime();
    if (GetTime() - lockStartTime >= LOCK_DELAY_SECONDS) LockBlock();
}

void Game::HardDrop()
{
    if (gameOver || paused || previewBlockHidden) return;

    vector<Position> departure = currentBlock.GetCellPosition();
    int droppedBlockId = currentBlock.id;
    int rowsDropped = 0;
    while (true)
    {
        currentBlock.Move(1, 0);
        if (IsBlockOutSide() || !BlockFits())
        {
            currentBlock.Move(-1, 0);
            break;
        }
        ++rowsDropped;
    }
    if (!previewMode) score += 2 * rowsDropped;
    if (rowsDropped > 0) lastActionWasRotation = false;
    lightningStartTime = rowsDropped > 0 ? GetTime() : -1.0;
    lightningBlockId = droppedBlockId;
    lightningStartRow = 20;
    lightningEndRow = -1;
    float columnSum = 0;
    for (Position tile : departure)
    {
        lightningStartRow = std::min(lightningStartRow, tile.row);
        lightningEndRow = std::max(lightningEndRow, tile.row + rowsDropped);
        columnSum += tile.col;
    }
    lightningCenterCol = columnSum / departure.size();
    impactStartTime = GetTime();
    impactStrength = 3.0f;
    impactCells = currentBlock.GetCellPosition();
    impactColor = GetCellColors()[droppedBlockId];
    if (settings.effects)
    {
        if (tutorialMode) PlaySound(tutorialDropSound);
        if (rowsDropped > 0) PlaySound(lightningSound);
        PlaySound(landSound);
    }
    if (previewMode) previewBlockHidden = true;
    else { LockBlock(true); if (tutorialMode) previewBlockHidden = true; }
}

bool Game::IsBlockOutSide(){
    vector<Position> tiles = currentBlock.GetCellPosition();
    //dinh nghia khoi do co nam ngoai hay khong 
    for(Position item:  tiles){
        if(grid.IsCellOutside(item.row,item.col)) return true;
    }
    return false;
}

void Game::RotateBlock(bool clockwise){
    if(!gameOver && !paused){
        if (currentBlock.id == 4) return;
        int from = currentBlock.RotationState();
        if (clockwise) currentBlock.Rotate(); else currentBlock.UndoRotation();
        // SRS clockwise kick offsets. Source coordinates use y-up; rows use y-down.
        static const Position jlstz[4][5] = {
            {{0,0},{0,-1},{-1,-1},{2,0},{2,-1}},
            {{0,0},{0,1},{1,1},{-2,0},{-2,1}},
            {{0,0},{0,1},{-1,1},{2,0},{2,1}},
            {{0,0},{0,-1},{1,-1},{-2,0},{-2,-1}}
        };
        static const Position iKicks[4][5] = {
            {{0,0},{0,-2},{0,1},{1,-2},{-2,1}},
            {{0,0},{0,-1},{0,2},{-2,-1},{1,2}},
            {{0,0},{0,2},{0,-1},{-1,2},{2,-1}},
            {{0,0},{0,1},{0,-2},{2,1},{-1,-2}}
        };
        static const Position jlstzLeft[4][5] = {
            {{0,0},{0,1},{-1,1},{2,0},{2,1}},
            {{0,0},{0,1},{1,1},{-2,0},{-2,1}},
            {{0,0},{0,-1},{-1,-1},{2,0},{2,-1}},
            {{0,0},{0,-1},{1,-1},{-2,0},{-2,-1}}
        };
        static const Position iKicksLeft[4][5] = {
            {{0,0},{0,-1},{0,2},{-2,-1},{1,2}},
            {{0,0},{0,2},{0,-1},{-1,2},{2,-1}},
            {{0,0},{0,1},{0,-2},{2,1},{-1,-2}},
            {{0,0},{0,-2},{0,1},{1,-2},{-2,1}}
        };
        const Position* kicks = currentBlock.id == 3 ?
            (clockwise ? iKicks[from] : iKicksLeft[from]) :
            (clockwise ? jlstz[from] : jlstzLeft[from]);
        for (int test = 0; test < 5; ++test)
        {
            Position kick = kicks[test];
            currentBlock.Move(kick.row, kick.col);
            if (BlockFits()) { lastActionWasRotation = true; if (settings.effects) PlaySound(tutorialMode ? tutorialRotateSound : rotateSound); OnSuccessfulMove(); return; }
            currentBlock.Move(-kick.row, -kick.col);
        }
        if (clockwise) currentBlock.UndoRotation(); else currentBlock.Rotate();
    }
}

void Game::LockBlock(bool hardDropped){
    lockStartTime = -1.0; lockResets = 0;
    bool tSpin = IsTSpin();
    vector<Position> tiles = currentBlock.GetCellPosition();
    if (!hardDropped)
    {
        if (settings.effects) PlaySound(landSound);
        impactStartTime = GetTime();
        impactStrength = 1.5f;
        impactCells = tiles;
        impactColor = GetCellColors()[currentBlock.id];
    }
    for (Position item : tiles)
        if (item.row < 0)
        {
            gameOver = true;
            return;
        }
    for (Position item : tiles){
        grid.grid[item.row][item.col] = currentBlock.id;
    }
    vector<int> clearedRows;
    int LineClear = grid.ClearFullRows(&clearedRows);
    int previousScore = score;
    AwardLockScore(LineClear, tSpin);
    statistics.RecordLock(LineClear, tSpin, combo, LineClear > 0 && IsBoardEmpty());
    if(LineClear>0){
        impactStartTime = GetTime();
        impactStrength = static_cast<float>(4 + 2 * LineClear);
        impactColor = GetCellColors()[currentBlock.id];
        impactCells.clear();
        for (int row : clearedRows)
            for (int col = 0; col < 10; ++col)
                impactCells.push_back({row, col});
        linesCleared += LineClear;
        clearEffectRows = clearedRows;
        clearEffectPoints = score - previousScore;
        clearEffectStartTime = GetTime();
        if (settings.effects) PlaySound(tutorialMode ? tutorialClearSound : clearSound);
    } else if (tSpin) {
        clearEffectRows.clear();
        clearEffectPoints = score - previousScore;
        clearEffectStartTime = GetTime();
    }
    lastActionWasRotation = false;
    currentBlock = nextBlock;
    canHold = true;
    if(BlockFits() == false){
        gameOver = true;
        while(BlockFits() == false)       // đẩy khối lên cho đến khi hết đè
            currentBlock.Move(-1, 0);
        return;
    }
    nextBlock = GetRandomBlock();
}

bool Game::BlockFits(){
    return BlockFits(currentBlock);
}

bool Game::BlockFits(Block block){
    vector<Position> tiles  = block.GetCellPosition();
    for(Position item : tiles){
        if (item.col < 0 || item.col >= 10 || item.row >= 20) return false;
        if(grid.IsCellEmpty(item.row,item.col)==false) return false; 
    }
    return true;
}

void Game::Reset()
{
    statistics.Reset();
    paused = false;
    hasHold = false;
    canHold = true;
    linesCleared = 0;
    repeatDirection = 0;
    nextSoftDropRepeat = 0;
    lockStartTime = -1.0; lockResets = 0;
    lastActionWasRotation = false; combo = -1; backToBack = false;
    clearEffectRows.clear();
    clearEffectStartTime = -1.0;
    clearEffectPoints = 0;
    clearEffectLabel.clear();
    impactStartTime = -1.0;
    impactStrength = 0.0f;
    impactCells.clear();
    lightningStartTime = -1.0;
    grid.Initialize();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
    score=0;
}

void Game::UpdateScore(int LineClear, int moveBlockDown){
    if (LineClear > 0) AwardLockScore(LineClear, false);
    score += moveBlockDown;
}

bool Game::IsTSpin() const
{
    if (currentBlock.id != 6 || !lastActionWasRotation) return false;
    Position center = currentBlock.RotationCenter();
    int occupied = 0;
    for (int rowOffset : {-1, 1})
        for (int colOffset : {-1, 1}) {
            int row = center.row + rowOffset;
            int col = center.col + colOffset;
            if (row < 0 || row >= 20 || col < 0 || col >= 10 || grid.grid[row][col] != 0)
                ++occupied;
        }
    return occupied >= 3;
}

void Game::AwardLockScore(int cleared, bool tSpin)
{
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
    } else combo = -1;
    score += base + bonus;
    if (tutorialMode && (cleared > 0 || tSpin) && settings.effects) PlaySound(tutorialRewardSound);
    clearEffectLabel.clear();
    if (tSpin) clearEffectLabel = "T-SPIN";
    else if (cleared == 4) clearEffectLabel = "TETRIS";
    if (continuedBackToBack)
        clearEffectLabel += " B2B";
    if (combo > 0) clearEffectLabel += " COMBO x" + std::to_string(combo + 1);
}

bool Game::IsBoardEmpty() const
{
    for (int row = 0; row < 20; ++row)
    {
        for (int col = 0; col < 10; ++col)
        {
            if (grid.grid[row][col] != 0)
            {
                return false;
            }
        }
    }

    return true;
}