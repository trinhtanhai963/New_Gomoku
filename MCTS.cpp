#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#define BOARD_SIZE 15

// not win: -1
// player:   0
// bot:      1
// empty:    2

#pragma region declare_area
std::mt19937 rng(std::chrono::steady_clock::now().time_since_epoch().count());
int8_t board[BOARD_SIZE + 1][BOARD_SIZE + 1];
char player_char = 'X';
char bot_char = 'O';

int8_t isEndGame();
void pre_process();
void print_board();
int32_t rnd(int32_t l, int32_t r);
bool isWin(int row, int col);
bool notempty(int row, int col);
#pragma endregion

int main(){
    pre_process();

    int8_t choose = 1;
    printf("1: Dấu X\n2: Dấu O\nLựa chọn của bạn: ");
    scanf("%d", &choose);
    if(choose == 2){
        player_char = 'O';
        bot_char = 'X';
    }

    board[1][2] = 1;
    board[2][3] = 1;
    board[3][4] = 1;
    board[4][5] = 1;
    board[5][6] = 1;
    
    print_board();
    printf("%d", isWin(3, 4));
    
    return 0;
}

int32_t rnd(int32_t l, int32_t r){
    return std::uniform_int_distribution<int32_t>(l, r)(rng);
}

int8_t iden(int row, int col){
    if(board[row][col] == 2) return 0;
    else if(board[row][col] == 1) return 1;
    else return -1;
}

bool isWin(int row, int col){
    // isWin becomes true when 5 consecutive blocks in a straight line sum up to 5.
    if(row - 2 >= 1 && row + 2 <= BOARD_SIZE){
        int8_t sieve = iden(row-2, col) + iden(row-1, col) + iden(row, col)
         + iden(row+1, col) + iden(row+2, col);
        if(sieve == 5 || sieve == -5) return 1;
    }

    if(row - 2 >= 1 && col - 2 >= 1 && row + 2 <= BOARD_SIZE && col + 2 <= BOARD_SIZE){
        int8_t sieve = iden(row-2, col-2) + iden(row-1, col-1) + iden(row, col)
         + iden(row+1, col+1) + iden(row+2, col+2);
        if(sieve == 5 || sieve == -5) return 1;
    }

    if(col - 2 >= 1 && col + 2 <= BOARD_SIZE){
        int8_t sieve = iden(row, col-2) + iden(row, col-1) + iden(row, col)
         + iden(row, col+1) + iden(row+2, col+2);
        if(sieve == 5 || sieve == -5) return 1;
    }

    if(row - 2 >= 1 && col - 2 >= 1 && row + 2 <= BOARD_SIZE && col + 2 <= BOARD_SIZE){
        int8_t sieve = iden(row-2, col+2) + iden(row-1, col+1) + iden(row, col)
         + iden(row+1, col-1) + iden(row+2, col-2);
        if(sieve == 5 || sieve == -5) return 1;
    }

    return 0;
}

int8_t isEndGame(){
    //if board is full
    bool isfull = true;
    for(int i = 1; i <= BOARD_SIZE; i++)
        for(int j = 1; j <= BOARD_SIZE; j++){
            if(board[i][j] == 0){
                isfull = false;
                break;
            }
        }
    if(isfull == true) return -1;

    for(int i = 1; i <= BOARD_SIZE; i++){
        for(int j = 1; j <= BOARD_SIZE; j++){
            if(isWin(i, j)) return board[i][j];
        }
    }
    return -1;
}

void pre_process(){
    for(int i = 1; i <= BOARD_SIZE; i++){
        std::fill_n(board[i], BOARD_SIZE+1, 2);
    }
}

void print_board() {
    // 1. In chỉ số cột (1 -> 15) ở hàng trên cùng
    printf("\n    ");
    for (int j = 1; j <= BOARD_SIZE; j++) {
        printf("%2d  ", j);
    }
    printf("\n");

    // 2. In đường viền trên
    printf("  +");
    for (int j = 0; j < BOARD_SIZE; j++) {
        printf("---+");
    }
    printf("\n");

    // 3. In từng hàng của bàn cờ
    for (int i = 1; i <= BOARD_SIZE; i++) {
        printf("%2d|", i); // In chỉ số hàng bên trái (1 -> 15)

        for (int j = 1; j <= BOARD_SIZE; j++) {
            if (board[i][j] == 2) {
                printf("   |"); // Ô trống
            } else if (board[i][j] == 1) {
                printf(" %c |", bot_char); // Ô của Bot
            } else {
                printf(" %c |", player_char); // Ô của Ngưòi chơi (ví dụ board[i][j] == -1 hoặc giá trị khác)
            }
        }
        printf("\n");

        // Đường ngăn cách giữa các hàng
        printf("  +");
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("---+");
        }
        printf("\n");
    }
}