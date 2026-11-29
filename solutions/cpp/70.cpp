// 70. Climbing Stairs
#include "common.h"
class Solution {
public:
    unordered_map<int, int> memo;
    int N;
    int dfs(int i) {
        if (i >= N) return i == N ? 1 : 0;
        if (!memo.count(i)) memo[i] = dfs(i + 1) + dfs(i + 2);
        return memo[i];
    }
    int climbStairs(int n) {
        N = n;
        return dfs(0);
    }
};
