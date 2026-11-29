// 1049. Last Stone Weight II
#include "common.h"

class Solution {
public:
    // 子集和可达集合 DP，dp |= {a+i}；答案 min |sum - 2*i|。
    int lastStoneWeightII(vector<int>& A) {
        int sumA = accumulate(A.begin(), A.end(), 0);
        vector<char> dp(sumA + 1, 0);
        dp[0] = 1;
        int reachable = 0;
        for (int a : A) {
            for (int i = reachable; i >= 0; i--)
                if (dp[i]) dp[i + a] = 1;
            reachable += a;
        }
        int ans = sumA;
        for (int i = 0; i <= sumA; i++)
            if (dp[i]) ans = min(ans, abs(sumA - 2 * i));
        return ans;
    }
};
