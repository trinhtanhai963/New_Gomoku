#include "board.h"

uint8_t neighbours[BOARD_SIZE * BOARD_SIZE + 2][NUMBER_OF_NEIGHBOURS];
uint8_t neighboursCount[BOARD_SIZE * BOARD_SIZE + 2];
char player_char = 'X';
char bot_char = 'O';
int8_t first_play = 0;
uint8_t moveCount = 0;

// draw:    -2 (2*n+1)*(2*n+1)
// not win: -1
// player:   0
// bot:      1
// empty:    2

uint8_t GameBoard[BOARD_SIZE * BOARD_SIZE + 2];
uint8_t moves[BOARD_SIZE * BOARD_SIZE + 2];
uint8_t idx[BOARD_SIZE * BOARD_SIZE + 2];
uint8_t sz = 1;

uint8_t hashBoard(uint8_t x, uint8_t y)
{
    return (x - 1) * BOARD_SIZE + y;
}

void GameState::erase(uint8_t squareid)
{
    std::swap(moves[idx[squareid]], moves[sz]);
    idx[moves[idx[squareid]]] = idx[squareid];
    idx[squareid] = sz;
    sz--;
}

void GameState::add(uint8_t squareid)
{
    if (idx[squareid] <= sz)
        return;
    std::swap(moves[++sz], moves[idx[squareid]]);
    idx[moves[idx[squareid]]] = idx[squareid];
    idx[squareid] = sz;
}

void GameState::use(uint8_t x, uint8_t y)
{
    uint8_t id = hashBoard(x, y);
    GameBoard[id] = abs(first_play - moveCount % 2);

    erase(id);
    for (int i = 0; i < neighboursCount[id]; i++)
        add(neighbours[id][i]);
}

GameState::GameState()
{
    std::fill_n(GameBoard, BOARD_SIZE * BOARD_SIZE + 2, 2);
    moves[1] = (hashBoard(8, 8));
    idx[moves[1]] = 1;
    int d = 2;
    for (uint8_t k = 1; k <= BOARD_SIZE * BOARD_SIZE; k++)
    {
        if (k == moves[1])
            continue;
        moves[d] = k;
        idx[k] = d;
        d++;
    }
}

void play(GameState *GS)
{
    int8_t choose = 1;
    printf("1: Dấu X\n2: Dấu O\nLựa chọn của bạn: ");
    scanf("%hhd", &choose);
    if (choose == 2)
    {
        player_char = 'O';
        bot_char = 'X';
    }
    printf("\f");

    printf("Ai là người đi trước?\n1.Bạn\n2.Bot\nNhập lựa chọn: ");
    scanf("%hhd", &choose);
    if (choose == 2)
    {
        first_play = 1;
    }
    printf("\f");

    int8_t state = -1;
    while (state == -1)
    {
        int8_t whoturn = abs(first_play - moveCount % 2);
        int8_t x = 0, y = 0;
        if (whoturn == 0)
        {
            printf("Lượt của bạn: \n");
            scanf("%hhd %hhd", &x, &y);
            GS->GameBoard[hashBoard(x, y)] = 0;
        }
        else
        {
            printf("Lượt của Bot: \n"); /*
             std::pair<int, int> move = randomplay(GS);
             x = move.first;
             y = move.second;
             GS->GameBoard[hashBoard(x, y)] = 1;*/
        }
        moveCount++;
        state = isEndGame(GS, x, y);
        print_board(GS);
    }
}

bool isWin(GameState *GS, int row, int col)
{
    /*
        2   1   4
          \ | /
        3 - O - 3
          / | \
        4   1   2
    */
    auto &board = GS->GameBoard;
    if (board[hashBoard(row, col)] == 2)
        return 0;
    int r = row, c = col;

    // Vertical line
    int8_t p1 = 0;
    r = row - 1;
    while (r >= 1 && board[hashBoard(r, c)] == board[hashBoard(row, col)])
    {
        p1++;
        r--;
    }
    r = row + 1;
    while (r <= BOARD_SIZE && board[hashBoard(r, c)] == board[hashBoard(row, col)])
    {
        p1++;
        r++;
    }
    if (p1 + 1 >= 5)
        return 1;

    // Top left - Bottom right
    int8_t p2 = 0;
    r = row - 1;
    c = col - 1;
    while (r >= 1 && c >= 1 && board[hashBoard(r, c)] == board[hashBoard(row, col)])
    {
        p2++;
        r--;
        c--;
    }
    r = row + 1;
    c = col + 1;
    while (r <= BOARD_SIZE && c <= BOARD_SIZE && board[hashBoard(r, c)] == board[hashBoard(row, col)])
    {
        p2++;
        r++;
        c++;
    }
    if (p2 + 1 >= 5)
        return 1;

    // Horizontal line
    int8_t p3 = 0;
    c = col - 1;
    r = row;
    while (c >= 1 && board[hashBoard(r, c)] == board[hashBoard(row, col)])
    {
        p3++;
        c--;
    }
    c = col + 1;
    while (c <= BOARD_SIZE && board[hashBoard(r, c)] == board[hashBoard(row, col)])
    {
        p3++;
        c++;
    }
    if (p3 + 1 >= 5)
        return 1;

    // Top right - Bottom left
    int8_t p4 = 0;
    r = row - 1;
    c = col + 1;
    while (r >= 1 && c <= BOARD_SIZE && board[hashBoard(r, c)] == board[hashBoard(row, col)])
    {
        p4++;
        r--;
        c++;
    }
    r = row + 1;
    c = col - 1;
    while (r <= BOARD_SIZE && c >= 1 && board[hashBoard(r, c)] == board[hashBoard(row, col)])
    {
        p4++;
        r++;
        c--;
    }
    if (p4 + 1 >= 5)
        return 1;

    return 0;
}

int8_t isEndGame(GameState *GS, int8_t lastmove_x, int8_t lastmove_y)
{
    if (isWin(GS, lastmove_x, lastmove_y))
        return GS->GameBoard[hashBoard(lastmove_x, lastmove_y)];

    // if board is full
    if (moveCount >= 225)
        return -2;

    return -1;
}

void pre_process()
{
    for (uint8_t x = 1; x <= BOARD_SIZE; x++)
        for (int y = 1; y <= BOARD_SIZE; y++)
        {
            uint8_t id = (x - 1) * BOARD_SIZE + y;
            int index = 0;

            for (uint8_t nx = std::max(1, x - NEIGH_RANGE); nx <= std::min(BOARD_SIZE, x + NEIGH_RANGE); nx++)
            {
                for (uint8_t ny = std::max(1, y - NEIGH_RANGE); ny <= std::min(BOARD_SIZE, y + NEIGH_RANGE); ny++)
                {
                    uint8_t idn = (nx - 1) * BOARD_SIZE + ny;
                    if (idn == id)
                        continue;
                    neighbours[id][index++] = idn;
                }
            }

            neighboursCount[id] = index;
        }
}

void print_board(GameState *GS)
{
    // 1. In chỉ số cột (1 -> 15) ở hàng trên cùng
    printf("\n    ");
    for (int j = 1; j <= BOARD_SIZE; j++)
    {
        printf("%2d  ", j);
    }
    printf("\n");

    // 2. In đường viền trên
    printf("  +");
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        printf("---+");
    }
    printf("\n");

    // 3. In từng hàng của bàn cờ
    for (int i = 1; i <= BOARD_SIZE; i++)
    {
        printf("%2d|", i); // In chỉ số hàng bên trái (1 -> 15)

        for (int j = 1; j <= BOARD_SIZE; j++)
        {
            if (GS->GameBoard[hashBoard(i, j)] == 2)
            {
                printf("   |"); // Ô trống
            }
            else if (GS->GameBoard[hashBoard(i, j)] == 1)
            {
                printf(" %c |", bot_char); // Ô của Bot
            }
            else
            {
                printf(" %c |", player_char); // Ô của Ngưòi chơi (ví dụ board[hashBoard(i, j)] == -1 hoặc giá trị khác)
            }
        }
        printf("\n");

        // Đường ngăn cách giữa các hàng
        printf("  +");
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("---+");
        }
        printf("\n");
    }
}
