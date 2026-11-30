// 464. Can I Win
#include "common.h"

// 记忆化 minimax DFS。Python 用剩余数字列表的字符串作 memo 键；
// 由于剩余数字始终是 1..max 的升序子集，用 bitmask 表示同一状态，等价且更省。
static int maxc;
static int8_t *memo; // -1 未知, 0 假, 1 真

static int dfs(int mask, int total) {
    if (memo[mask] != -1) return memo[mask];
    // 若剩余最大数字 >= 剩余目标，当前玩家直接获胜
    int hi = 0;
    for (int i = 0; i < maxc; i++) if (mask & (1 << i)) hi = i + 1;
    if (hi >= total) { memo[mask] = 1; return 1; }
    for (int i = 0; i < maxc; i++) {
        if (mask & (1 << i)) {
            // 尝试移除一个数字，看对手是否必输
            if (!dfs(mask ^ (1 << i), total - (i + 1))) {
                memo[mask] = 1;
                return 1;
            }
        }
    }
    memo[mask] = 0;
    return 0;
}

bool canIWin(int maxChoosableInteger, int desiredTotal) {
    // 所有可选数字之和小于目标分数，谁都赢不了
    if ((1 + maxChoosableInteger) * maxChoosableInteger / 2 < desiredTotal)
        return false;
    maxc = maxChoosableInteger;
    int size = 1 << maxc;
    memo = (int8_t*)malloc(size);
    for (int i = 0; i < size; i++) memo[i] = -1;
    int full = (1 << maxc) - 1;
    bool ans = dfs(full, desiredTotal);
    free(memo);
    return ans;
}
