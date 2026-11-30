#include "MCTS.h"

// draw:    -2 (2*n+1)*(2*n+1)
// not win: -1
// player:   0
// bot:      1
// empty:    2

uint64_t rdseed = 88172645463325252ULL;

struct Node
{
    int parent_idx = -1;
    int first_child_idx = -1;
    int winCount = 0;
    int visitCount = 0;

    Node(int _parenti, int _fci) : parent_idx(_parenti), first_child_idx(_fci) {}
};

uint8_t wyrand(uint64_t &state, uint8_t r);

uint8_t wyrand(uint64_t &state, uint8_t r)
{
    if (r <= 1)
        return 1;

    state += 0xa0761d6478bd642full;
    __uint128_t temp = (__uint128_t)(state) * (state ^ 0xe7037ed1a0b428dbULL);
    uint64_t x = (uint64_t)(temp >> 64) ^ (uint64_t)(temp);

    temp = (__uint128_t)x * (uint64_t)(r);
    return (uint8_t)(temp >> 64) + 1;
}