#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <random>


const int GRID_X = 11;   // lề trái của lưới
const int GRID_Y = 11;   // lề trên của lưới

using namespace std;

static mt19937 rng(random_device{}()); //ham random

Game::Game()
{
    grid = Grid();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock(); 
    nextBlock = GetRandomBlock();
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
    BeginScissorMode(GRID_X,GRID_Y,10*grid.getCellSize(),20*grid.getCellSize());
    grid.Draw();
    currentBlock.Draw();
    EndScissorMode();
}

void Game::HandleInput(){
    int keyPressed = GetKeyPressed();
    if (gameOver && IsKeyPressed(KEY_ENTER))
    {
        gameOver = false;
        Reset();
    }
    if (IsKeyPressed(KEY_LEFT)||IsKeyPressed(KEY_A))  MoveBlockLeft();   // sang trái: cột -1
    if (IsKeyPressed(KEY_RIGHT)||IsKeyPressed(KEY_D)) MoveBlockRight();    // sang phải: cột +1
    if (IsKeyPressed(KEY_DOWN)||IsKeyPressed(KEY_S))  MoveBlockDown();    // xuống: hàng +1
    if (IsKeyPressed(KEY_UP)||IsKeyPressed(KEY_W)) RotateBlock(); //Gọi hàm xoay khối
}

void Game::MoveBlockLeft()
{
     if (!gameOver)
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
   if (!gameOver)
    {
        currentBlock.Move(0, 1);
        if (IsBlockOutSide() || BlockFits() == false)
        {
            currentBlock.Move(0, -1);
        }
    }
}
void Game::MoveBlockDown()
{
   if (!gameOver)
    {
        currentBlock.Move(1, 0);
        if (IsBlockOutSide() || BlockFits() == false)
        {
            currentBlock.Move(-1, 0);
            LockBlock();
        }
    }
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
    if(!gameOver){
        currentBlock.Rotate();
        if(IsBlockOutSide()||BlockFits()==false) currentBlock.UndoRotation(); // neu ma out thi dung viec xoay khoi 
    }
}

void Game::LockBlock(){
    vector<Position> tiles = currentBlock.GetCellPosition();
    for (Position item : tiles){
        grid.grid[item.row][item.col] = currentBlock.id;
    }
    grid.ClearFullRows();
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
    grid.Initialize();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();

}