#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <random>
#include <string>

const int GRID_X = 11;   // lề trái của lưới
const int GRID_Y = 11;   // lề trên của lưới
constexpr double CLEAR_FLASH_SECONDS = 0.45;
constexpr double CLEAR_SCORE_SECONDS = 0.85;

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
    music = LoadMusicStream("Sounds/music.mp3");
    PlayMusicStream(music);
    rotateSound = LoadSound("Sounds/rotate.mp3");
    clearSound = LoadSound("Sounds/clear.mp3");

}

Game::~Game(){
    UnloadMusicStream(music);
    UnloadSound(rotateSound);
    UnloadSound(clearSound);
    CloseAudioDevice();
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
    return  {IBlock(), JBlock(), LBlock(), OBlock(), SBlock(), TBlock(), ZBlock()};
}

void Game::Draw()
{
    BeginScissorMode(GRID_X,GRID_Y,10*grid.getCellSize(),20*grid.getCellSize());  // niêm phong không cho vẽ ra ngoài viền trò chơi 
    grid.Draw();
    currentBlock.Draw(11,11);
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
    EndScissorMode(); // hàm End của niêm phng 

    if(nextBlock.id==3) nextBlock.Draw(255,290);
    else if(nextBlock.id==4) nextBlock.Draw(255,280);    
    else nextBlock.Draw(270,270);

    if (clearEffectStartTime >= 0.0)
    {
        double elapsed = GetTime() - clearEffectStartTime;
        if (elapsed < CLEAR_SCORE_SECONDS)
        {
            string bonus = "+" + to_string(clearEffectPoints);
            DrawText(bonus.c_str(), 350, 410, 28, WHITE);
        }
        else
        {
            clearEffectRows.clear();
            clearEffectStartTime = -1.0;
        }
    }
}

void Game::HandleInput(){
    if (gameOver && IsKeyPressed(KEY_ENTER))
    {
        gameOver = false;
        Reset();
    }
    if (!gameOver && (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_F1)))
    {
        paused = !paused;
        if (paused) PauseMusicStream(music);
        else ResumeMusicStream(music);
    }
    if (paused || gameOver) return;
    if (IsKeyPressed(KEY_SPACE))
    {
        HardDrop();
        return;
    }
    if (IsKeyPressed(KEY_LEFT)||IsKeyPressed(KEY_A))  MoveBlockLeft();   // sang trái: cột -1
    if (IsKeyPressed(KEY_RIGHT)||IsKeyPressed(KEY_D)) MoveBlockRight();    // sang phải: cột +1
    if (IsKeyPressed(KEY_DOWN)||IsKeyPressed(KEY_S)){
        if (MoveBlockDown()) UpdateScore(0,1); // chi cong diem neu khoi da roi 1 hang
    }   
    if (IsKeyPressed(KEY_UP)||IsKeyPressed(KEY_W)) RotateBlock(); //Gọi hàm xoay khối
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
    }
}
bool Game::MoveBlockDown()
{
    if (gameOver || paused) return false;

    currentBlock.Move(1, 0);
    if (IsBlockOutSide() || BlockFits() == false)
    {
        currentBlock.Move(-1, 0);
        LockBlock();
        return false;
    }
    return true;
}

void Game::HardDrop()
{
    if (gameOver || paused) return;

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
    score += 2 * rowsDropped;
    LockBlock();
}

bool Game::IsBlockOutSide(){
    vector<Position> tiles = currentBlock.GetCellPosition();
    //dinh nghia khoi do co nam ngoai hay khong 
    for(Position item:  tiles){
        if(grid.IsCellOutside(item.row,item.col)) return true;
    }
    return false;
}

void Game::RotateBlock(){
    if(!gameOver && !paused){
        currentBlock.Rotate();
        if(IsBlockOutSide()||BlockFits()==false) currentBlock.UndoRotation(); // neu ma out thi dung viec xoay khoi 
        else PlaySound(rotateSound);
    }
}

void Game::LockBlock(){
    vector<Position> tiles = currentBlock.GetCellPosition();
    for (Position item : tiles){
        grid.grid[item.row][item.col] = currentBlock.id;
    }
    vector<int> clearedRows;
    int LineClear = grid.ClearFullRows(&clearedRows);
    if(LineClear>0){
        int previousScore = score;
        UpdateScore(LineClear,0);
        clearEffectRows = clearedRows;
        clearEffectPoints = score - previousScore;
        clearEffectStartTime = GetTime();
        PlaySound(clearSound);
    } 
    currentBlock = nextBlock;
    if(BlockFits() == false){
        gameOver = true;
        while(BlockFits() == false)       // đẩy khối lên cho đến khi hết đè
            currentBlock.Move(-1, 0);
        return;
    }
    nextBlock = GetRandomBlock();
}

bool Game::BlockFits(){
    vector<Position> tiles  = currentBlock.GetCellPosition();
    for(Position item : tiles){
        if(grid.IsCellEmpty(item.row,item.col)==false) return false; 
    }
    return true;
}

void Game::Reset()
{
    paused = false;
    clearEffectRows.clear();
    clearEffectStartTime = -1.0;
    clearEffectPoints = 0;
    grid.Initialize();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
    UpdateScore(0,0);
    score=0;
}

void Game::UpdateScore(int LineClear, int moveBlockDown){
    switch (LineClear)
    {
    case 1:
        score +=100;
        break;
    case 2:
        score +=300;
        break;
    case 3:
        score +=500;
        break;
    case 4:
        score +=800;
        break;
    default:
        break;
    }
    score += moveBlockDown ;
}
