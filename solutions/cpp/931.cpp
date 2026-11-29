// 931. Minimum Falling Path Sum
#include "common.h"
class Solution {
public:
    // 自第二行起，每个元素累加上一行相邻三格的最小值，最后取末行最小
    int minFallingPathSum(vector<vector<int>>& A) {
        int n = A.size();
        for (int i = 1; i < n; i++)
            for (int j = 0; j < n; j++) {
                int lo = max(0, j - 1);
                int hi = min(j + 1, n - 1);     // 上一行 [lo, hi] 的最小值
                int mn = A[i - 1][j];
                for (int k = lo; k <= hi; k++) mn = min(mn, A[i - 1][k]);
                A[i][j] += mn;
            }
        return *min_element(A[n - 1].begin(), A[n - 1].end());
    }
};
