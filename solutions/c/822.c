// 822. Card Flipping Game
#include "common.h"

// 候选 = 出现在正反面所有数字的并集，减去那些同一张牌正反相同的数字（它们一定被选中）。
// 取候选中的最小值，没有则返回 0。
int flipgame(int* fronts, int frontsSize, int* backs, int backsSize) {
    // 值域 1..1000，用布尔数组模拟集合
    bool seen[1001];
    bool bad[1001];
    for (int i = 0; i <= 1000; i++) { seen[i] = false; bad[i] = false; }
    for (int i = 0; i < frontsSize; i++) {
        seen[fronts[i]] = true;
        seen[backs[i]] = true;
        if (fronts[i] == backs[i]) bad[fronts[i]] = true;
    }
    int best = 1001;
    for (int v = 1; v <= 1000; v++) {
        if (seen[v] && !bad[v] && v < best) best = v;
    }
    return best == 1001 ? 0 : best;
}
