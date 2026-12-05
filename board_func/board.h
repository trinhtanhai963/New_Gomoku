#ifndef __BOARD__
#define __BOARD__

#include <stdint.h>
#include <algorithm>
#include <stdio.h>

#define BOARD_SIZE 15
#define NEIGH_RANGE 3

class GameBoardBit
{
public:
    uint64_t board[2][4];

    uint8_t getBoardPos(uint8_t, uint8_t);
    uint8_t getBoardWord(uint8_t);
    uint8_t getBitPos(uint8_t);
    bool isCellOccupied(uint8_t, uint8_t, uint8_t);
    uint8_t makeMove(uint8_t, uint8_t, uint8_t);
    uint8_t undoMove(uint8_t, uint8_t, uint8_t);
};

class GameState
{
public: // Chuyển thành 4 int64;
    GameBoardBit GameBoard;
    uint8_t moves[BOARD_SIZE * BOARD_SIZE + 2];
    uint8_t idx[BOARD_SIZE * BOARD_SIZE + 2];
    uint8_t sz = 1;

    // uint8_t hashBoard(uint8_t x, uint8_t y);
    void erase(uint8_t squareid);
    void add(uint8_t squareid);
    void use(uint8_t x, uint8_t y);
    GameState();
};

const uint8_t NUMBER_OF_NEIGHBOURS = (2 * NEIGH_RANGE + 1) * (2 * NEIGH_RANGE + 1) - 1;

uint8_t whoturn();
uint8_t hashBoard(uint8_t x, uint8_t y);
int8_t isEndGame(GameState *GS, int8_t lastmove_x, int8_t lastmove_y);
void pre_process(GameState &GS);
void print_board(GameState *GS);
void play(GameState *GS);
bool isWin(GameState *GS, int row, int col);

#endif