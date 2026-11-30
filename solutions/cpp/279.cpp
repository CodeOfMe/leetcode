// 279. Perfect Squares
#include "common.h"
class Solution {
public:
    int numSquares(int n) {
        // 忠实还原 Python 的集合式 BFS：当前边界集合中每个和加上所有平方数得到下一层，
        // 去掉本层已出现的值。这里用 unordered_set 做去重，并只保留不超过 n 的和（剪枝）。
        if (n <= 0) return 0;
        int rootN = (int)sqrt((double)n);
        while ((rootN + 1) * (rootN + 1) <= n) rootN++;
        while (rootN * rootN > n) rootN--;

        unordered_set<int> coins;
        for (int i = 1; i <= rootN; i++) coins.insert(i * i);

        unordered_set<int> q = coins, seen = coins;
        int move = 1;
        while (!q.empty()) {
            if (q.count(n)) return move;
            unordered_set<int> nxt;
            for (int sm : q) {
                for (int c : coins) {
                    int v = sm + c;
                    if (v > n) continue;          // 超过 n 永远凑不出，剪枝
                    if (v == n) return move + 1;
                    if (!seen.count(v)) { seen.insert(v); nxt.insert(v); }
                }
            }
            q = nxt;
            move++;
        }
        return move;  // 四平方和定理保证 move <= 4
    }
};
