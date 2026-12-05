#include "board_func/board.h"
#include "MCTS_func/MCTS.h"

int main()
{
    GameState GS = GameState();

    pre_process(GS);
    play(&GS);
}