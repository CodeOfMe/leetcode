// 552. Student Attendance Record II
#include "common.h"
class Solution {
public:
    // 长度为 n 的出勤记录中，含不超过 1 个 'A' 且不含连续 3 个 'L' 的方案数
    // dp[0..2]: 无 A 且结尾连续 L 数为 0/1/2；dp[3..5]: 已有 1 个 A 且结尾连续 L 数为 0/1/2
    int checkRecord(int n) {
        const int mod = 1000000007;
        vector<long long> dp = {1, 0, 0, 1, 1, 0};
        for (int i = 1; i < n; i++) {
            long long sAll = (dp[0] + dp[1] + dp[2] + dp[3] + dp[4] + dp[5]) % mod;
            long long s3 = (dp[3] + dp[4] + dp[5]) % mod;
            vector<long long> ndp(6);
            ndp[0] = sAll;   // sum(dp) % mod
            ndp[1] = dp[0];
            ndp[2] = dp[1];
            ndp[3] = s3;     // sum(dp[3:]) % mod
            ndp[4] = dp[3];
            ndp[5] = dp[4];
            dp = ndp;
        }
        long long total = 0;
        for (int k = 0; k < 6; k++) total = (total + dp[k]) % mod;
        return (int)total;
    }
};
