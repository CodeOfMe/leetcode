// 664. Strange Printer
#include "common.h"

class Solution {
public:
    int strangePrinter(string s) {
        int n = (int)s.size();
        vector<vector<int>> memo(n, vector<int>(n, -1));
        return dp(s, memo, 0, n - 1);
    }

private:
    // 区间 DP 带记忆化，求打印 s[i..j] 的最少操作次数
    int dp(const string &s, vector<vector<int>> &memo, int i, int j) {
        if (i > j) return 0;
        int &ans = memo[i][j];
        if (ans != -1) return ans;
        ans = dp(s, memo, i + 1, j) + 1;
        for (int k = i + 1; k <= j; k++) {
            if (s[k] == s[i]) {
                ans = min(ans, dp(s, memo, i, k - 1) + dp(s, memo, k + 1, j));
            }
        }
        return ans;
    }
};
