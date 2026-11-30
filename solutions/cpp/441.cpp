// 441. Arranging Coins
#include "common.h"

// 贪心：逐层累加硬币数，累加和超过 n 时停止，返回可放置的层数。
class Solution {
public:
    int arrangeCoins(int n) {
        long long sm = 0;  // 当前累加和
        int res = 0;       // 最多层数
        for (int i = 1; i <= n; i++) {
            sm += i;       // 累加当前层的硬币数
            if (sm > n) break;  // 超过 n 则停止
            res++;         // 层数加一
        }
        return res;
    }
};
