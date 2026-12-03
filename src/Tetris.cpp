#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;
#define H 20
#define W 15
char board[H][W] = {};

int x, y, b;
int nextBlock;
int score = 0;
bool gameOver = false;
char blocks[][4][4] ={
        {{' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '}},
        {{' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'I','I','I','I'},
         {' ',' ',' ',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','T',' ',' '},
         {'T','T','T',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','S','S',' '},
         {'S','S',' ',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'Z','Z',' ',' '},
         {' ','Z','Z',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'J',' ',' ',' '},
         {'J','J','J',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ',' ','L',' '},
         {'L','L','L',' '},
         {' ',' ',' ',' '}}
};
bool canMove(int dx, int dy){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;
                if (xt < 1 || xt >= W-1 || yt >= H-1 ) return false;
                if (board[yt][xt] != ' ') return false;
            }
    return true;
}
void block2Board(){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ')
                board[y+i][x+j] = blocks[b][i][j];
}
void boardDelBlock(){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ')
                board[y+i][x+j] = ' ';
}
void xoayBlock(){
    char tam[4][4];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            tam[j][3 - i] = blocks[b][i][j];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            blocks[b][i][j] = tam[i][j];
}
void initBoard(){
    for (int i = 0 ; i < H ; i++)
        for (int j = 0 ; j < W ; j++)
            if (i == 0 || i == H-1 || j ==0 || j == W-1) board[i][j] = 
'#';
            else board[i][j] = ' ';
}

void draw(){
    system("cls");

    for (int i = 0; i < H; i++) {
    for (int j = 0; j < W; j++)
        cout << board[i][j];

    if (i == 2) cout << "     NEXT BLOCK";
    else if (i >= 3 && i <= 6) {
        cout << "     ";
        for (int j = 0; j < 4; j++)
            cout << blocks[nextBlock][i-3][j];
    }

    cout << endl;
}

    cout << "Score: " << score << endl;

    if (gameOver) {
        cout << "\n========== GAME OVER ==========" << endl;
        cout << "Final Score: " << score << endl;
    }
}

int removeLine(){
    int lines = 0;

    for (int i = H - 2; i >= 1; i--) {
        bool full = true;

        // Kiem tra hang da day
        for (int j = 1; j < W - 1; j++) {
            if (board[i][j] == ' ') {
                full = false;
                break;
            }
        }

        if (full) {
            lines++;

            // Dich cac hang phia tren xuong
            for (int row = i; row > 1; row--) {
                for (int col = 1; col < W - 1; col++) {
                    board[row][col] = board[row - 1][col];
                }
            }
            

            // Xoa hang tren cung
            for (int col = 1; col < W - 1; col++) {
                board[1][col] = ' ';
            }
            

            i++;
        }
    }
    return lines;
}


int main()
{
    srand(time(0));
    int soLanXoay = 0;
    x = 5; y = 0; b = rand()%7;
    nextBlock = rand()%7;
    initBoard();
    while (!gameOver){
        boardDelBlock();
        if (kbhit()){
            char c = getch();
            if (c == 'a' && canMove(-1,0)) x--;
            if (c == 'd' && canMove( 1,0)) x++;
            if (c == 'x' && canMove( 0,1)) y++;
               if (c == ' ') {
               while (canMove(0,1)) {
                     y++;
                 }
             }
            if (c == 'w') {
                xoayBlock();
                soLanXoay++;
                if (!canMove(0,0)) {
                    // khong xoay duoc thi xoay them 3 lan de ve lai nhu cu
                    xoayBlock(); xoayBlock(); xoayBlock();
                    soLanXoay--;
                }
            }
            if (c == 'q') break;
        }
        if (canMove(0,1)) y++;
        else{
            block2Board();
            // xoay cho du 4 lan de khoi tro ve huong ban dau
            while (soLanXoay % 4 != 0) {
                xoayBlock();
                soLanXoay++;
            }
            soLanXoay = 0;
            int lines = removeLine();
            score += lines * 100;

            x = 5;
            y = 0;
            b = nextBlock;
            nextBlock = rand()%7;

            // Kiem tra vi tri xuat hien cua khoi moi
            if (!canMove(0,0)) {
            gameOver = true;
            }
        }
        block2Board();
        draw();
        Sleep(500);
    }
    draw();
    return 0;
}
