// 918. Maximum Sum Circular Subarray
#include "common.h"
class Solution {
public:
    int maxSubarraySumCircular(vector<int>& A) {
        int n = A.size();
        vector<long long> rMx(n + 1, LLONG_MIN);
        long long lMn = LLONG_MAX, res = LLONG_MIN, lSm = 0, rSm = 0, preSm = 0;
        // 从右向左前缀和，rMx[i] 为从 i 起的最大后缀和
        for (int i = n - 1; i >= 0; i--) {
            rSm += A[i];
            rMx[i] = max(rMx[i + 1], rSm);
        }
        for (int i = 0; i < n; i++) {
            preSm += A[i];
            lMn = min(lMn, lSm);            // 最小子数组和，处理环形边界
            res = max(res, preSm);
            res = max(res, preSm - lMn);
            res = max(res, preSm + rMx[i + 1]);
            lSm += A[i];
        }
        return (int)res;
    }
};
