// 363. 矩形区域不超过 K 的最大数值和
#include "common.h"

class Solution {
public:
    // 列压缩成 1D + 前缀和 + 有序集合(lower_bound)，忠实还原 Python 的 bisect 思路
    int maxSumSubmatrix(vector<vector<int>>& matrix, int k) {
        const long long INF = (1LL << 60);
        int rows = matrix.size(), cols = matrix[0].size();
        long long mxTotal = -INF;
        for (int l = 0; l < cols; l++) {
            vector<long long> dp(rows, 0);
            for (int r = l; r < cols; r++) {
                for (int i = 0; i < rows; i++) dp[i] += matrix[i][r];
                set<long long> sums;
                sums.insert(INF);          // 哨兵，等价 Python 的 +inf
                long long cur = 0, mx = -INF;
                for (int i = 0; i < rows; i++) {
                    sums.insert(cur);
                    cur += dp[i];
                    auto it = sums.lower_bound(cur - k);
                    long long cand = (*it == INF) ? -INF : cur - *it;
                    if (cand > mx) mx = cand;
                }
                if (mx > mxTotal) mxTotal = mx;
            }
        }
        return (int)mxTotal;
    }
};
