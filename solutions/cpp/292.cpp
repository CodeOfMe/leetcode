// 292. Nim Game
#include "common.h"
class Solution {
public:
    bool canWinNim(int n) {
        // 只要 n 不是 4 的倍数先手就能赢
        return n % 4 != 0;
    }
};
