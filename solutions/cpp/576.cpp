// 576. Out of Boundary Paths
#include "common.h"

class Solution {
    static const long long MOD = 1000000007LL;
    int m_, n_, maxMove_;
    unordered_map<long long, int> memo;

    // 在给定步数内从 (i,j) 出发到达边界的方案数（记忆化搜索）
    long long dfs(int i, int j, int k) {
        bool out = (i < 0 || j < 0 || i >= m_ || j >= n_);
        if (k >= 0 && out) return 1;  // 越界且步数未用尽，记一次成功
        if (k < 0) return 0;          // 步数用尽仍未越界

        long long key = ((long long)i * n_ + j) * (maxMove_ + 1) + k;
        auto it = memo.find(key);
        if (it != memo.end()) return it->second;

        long long res = 0;
        res += dfs(i + 1, j, k - 1);
        res += dfs(i - 1, j, k - 1);
        res += dfs(i, j + 1, k - 1);
        res += dfs(i, j - 1, k - 1);
        res %= MOD;
        memo[key] = (int)res;
        return res;
    }

public:
    int findPaths(int m, int n, int N, int i, int j) {
        m_ = m; n_ = n; maxMove_ = N;
        memo.clear();
        return (int)dfs(i, j, N);
    }
};
