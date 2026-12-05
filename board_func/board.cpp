#include "board.h"
#include <immintrin.h>
#define BOT 1
#define PLAYER 0

uint8_t neighbours[BOARD_SIZE * BOARD_SIZE + 2][NUMBER_OF_NEIGHBOURS];
uint8_t neighboursCount[BOARD_SIZE * BOARD_SIZE + 2];
char player_char = 'X';
char bot_char = 'O';
uint8_t first_play = 0;
uint8_t moveCount = 0;

// draw:    -2
// not win: -1
// player:   0
// bot:      1
// empty:    2

bool checkCase(GameBoardBit &, uint8_t);

uint8_t GameBoardBit::getBoardPos(uint8_t row, uint8_t col)
{
    return ((row << 4) | col);
}

uint8_t GameBoardBit::getBoardWord(uint8_t pos)
{
    return (pos >> 6);
}

uint8_t GameBoardBit::getBitPos(uint8_t pos)
{
    return (pos & 63);
}

bool GameBoardBit::isCellOccupied(uint8_t who, uint8_t word, uint8_t bit)
{
    return ((board[who][word] >> bit) & 1ULL);
}

uint8_t GameBoardBit::makeMove(uint8_t who, uint8_t word, uint8_t bit)
{
    if (isCellOccupied(0, word, bit) && isCellOccupied(1, word, bit))
    {
        return -1;
    }

    board[who][word] |= (1ULL << bit);
    return 1;
}

uint8_t GameBoardBit::undoMove(uint8_t who, uint8_t word, uint8_t bit)
{
    if (isCellOccupied(0, word, bit) && isCellOccupied(1, word, bit))
    {
        return -1;
    }

    board[who][word] |= ~(1ULL << bit);
    return 1;
}

void GameState::erase(uint8_t cellID)
{
    std::swap(moves[idx[cellID]], moves[sz]);
    idx[moves[idx[cellID]]] = idx[cellID];
    idx[cellID] = sz;
    sz--;
}

void GameState::add(uint8_t cellID)
{
    if (idx[cellID] <= sz)
        return;
    std::swap(moves[++sz], moves[idx[cellID]]);
    idx[moves[idx[cellID]]] = idx[cellID];
    idx[cellID] = sz;
}

void GameState::use(uint8_t x, uint8_t y)
{
    uint8_t cellID = GameBoard.getBoardPos(x, y);
    GameBoard.makeMove(whoturn(), GameBoard.getBoardWord(cellID), GameBoard.getBitPos(cellID));

    erase(cellID);
    for (int i = 0; i < neighboursCount[cellID]; i++)
    {
        add(neighbours[cellID][i]);
    }
}

GameState::GameState()
{
    for (int i = 0; i < 4; i++)
    {
        GameBoard.board[0][i] = 0;
        GameBoard.board[1][i] = 0;
    }
    moves[0] = GameBoard.getBoardPos(8, 8);
    idx[moves[0]] = 0;
    int d = 1;
    for (uint8_t k = 1; k <= BOARD_SIZE * BOARD_SIZE; k++)
    {
        if (k == moves[1])
            continue;
        moves[d] = k;
        idx[k] = d;
        d++;
    }
}

uint8_t whoturn()
{
    return ((first_play ^ moveCount) & 1);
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
        int8_t x = 0, y = 0;
        if (whoturn() == 0)
        {
            printf("Lượt của bạn: \n");
            scanf("%hhd %hhd", &x, &y);
            GS->use(x - 1, y - 1);
            // GS->GameBoard[hashBoard(x, y)] = 0;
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
        if (state == 0)
        {
            printf("Player Win!");
        }
        else if (state == 1)
        {
            printf("Bot Win!");
        }
        else if (state == 2)
        {
            printf("DRAW!");
        }
    }
}

template <uint8_t d>
inline __m256i shiftDbit(__m256i bitboard)
{
    __m256i los = _mm256_srli_epi64(bitboard, d);
    __m256i zero = _mm256_setzero_si256();
    __m256i sorted = _mm256_permute4x64_epi64(bitboard, _MM_SHUFFLE(0, 3, 2, 1));
    __m256i midd = _mm256_blend_epi32(sorted, zero, 0xC0);
    __m256i his = _mm256_slli_epi64(midd, (64 - d));
    return _mm256_or_si256(los, his);
}

template <uint8_t d>
inline __m256i checkLine(__m256i bitboard)
{
    __m256i res = _mm256_and_si256(bitboard, shiftDbit<d>(bitboard));
    res = _mm256_and_si256(res, shiftDbit<(d << 1)>(res));
    return _mm256_and_si256(res, shiftDbit<d>(res));
}

template <uint8_t d>
bool checkCase(GameState *GS)
{
    __m256i b0 = _mm256_loadu_si256(reinterpret_cast<const __m256i *>(GS->GameBoard.board[0]));
    __m256i b1 = _mm256_loadu_si256(reinterpret_cast<const __m256i *>(GS->GameBoard.board[1]));

    __m256i res = _mm256_or_si256(checkLine<d>(b0), checkLine<d>(b1));
    return !_mm256_testz_si256(res, res);
}

bool isWin(GameState *GS, int row, int col)
{
    return (checkCase<1>(GS) || checkCase<15>(GS) || checkCase<16>(GS) || checkCase<17>(GS));
}

int8_t isEndGame(GameState *GS, int8_t lastmove_x, int8_t lastmove_y)
{
    if (isWin(GS, lastmove_x, lastmove_y))
        return whoturn();

    // if board is full
    if (moveCount >= 225)
        return -2;

    return -1;
}

void pre_process(GameState &GS)
{
    for (uint8_t x = 0; x < BOARD_SIZE; x++)
        for (uint8_t y = 0; y < BOARD_SIZE; y++)
        {
            uint8_t id = GS.GameBoard.getBoardPos(x, y);
            int index = 0;

            for (uint8_t nx = std::max(0, x - NEIGH_RANGE); nx < std::min(BOARD_SIZE, x + NEIGH_RANGE); nx++)
            {
                for (uint8_t ny = std::max(0, y - NEIGH_RANGE); ny < std::min(BOARD_SIZE, y + NEIGH_RANGE); ny++)
                {
                    uint8_t idn = GS.GameBoard.getBoardPos(nx, ny);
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
    printf("\n   ");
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
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        printf("%2d|", i + 1); // In chỉ số hàng bên trái (1 -> 15)

        for (int j = 0; j < BOARD_SIZE; j++)
        {
            uint8_t pos = GS->GameBoard.getBoardPos(i, j);
            uint8_t word = GS->GameBoard.getBoardWord(pos);
            uint8_t bit = GS->GameBoard.getBitPos(pos);

            if (GS->GameBoard.isCellOccupied(BOT, word, bit))
            {
                printf(" %c |", bot_char); // Ô của Bot
            }
            else if (GS->GameBoard.isCellOccupied(PLAYER, word, bit))
            {
                printf(" %c |", player_char); // Ô của Ngưòi chơi (ví dụ board[hashBoard(i, j)] == -1 hoặc giá trị khác)
            }
            else
            {
                printf("   |"); // Ô trống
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
