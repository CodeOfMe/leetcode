// 764. Largest Plus Sign
#include "common.h"
class Solution {
public:
    // dp[i][j][0..3] 分别是该点向上/左/下/右连续 1 的最大长度。矿点跳过。
    int orderOfLargestPlusSign(int N, vector<vector<int>>& mines) {
        unordered_set<int> mineSet;
        for (auto& m : mines) mineSet.insert(m[0] * N + m[1]);

        vector<vector<array<int, 4>>> dp(N, vector<array<int, 4>>(N, {0, 0, 0, 0}));
        int res = 0;

        // 上、左方向
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (!mineSet.count(i * N + j)) {
                    dp[i][j][0] = (i > 0) ? dp[i - 1][j][0] + 1 : 1;
                    dp[i][j][1] = (j > 0) ? dp[i][j - 1][1] + 1 : 1;
                }
            }
        }
        // 下、右方向，并更新结果
        for (int i = N - 1; i >= 0; i--) {
            for (int j = N - 1; j >= 0; j--) {
                if (!mineSet.count(i * N + j)) {
                    dp[i][j][2] = (i + 1 < N) ? dp[i + 1][j][2] + 1 : 1;
                    dp[i][j][3] = (j + 1 < N) ? dp[i][j + 1][3] + 1 : 1;
                    res = max(res, min({dp[i][j][0], dp[i][j][1], dp[i][j][2], dp[i][j][3]}));
                }
            }
        }
        return res;
    }
};
