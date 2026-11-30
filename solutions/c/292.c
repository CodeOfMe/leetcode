// 292. Nim Game
#include "common.h"

// 只要 n 不是 4 的倍数先手就能赢
bool canWinNim(int n) {
    return n % 4 != 0;
}
