// 891. Sum of Subsequence Widths
#include "common.h"
class Solution {
public:
    int sumSubseqWidths(vector<int>& A) {
        sort(A.begin(), A.end());                       // 排序
        const long long MOD = 1000000007LL;
        long long res = 0;
        int n = A.size();
        for (int i = 0; i < n; i++) {
            res *= 2;                                   // res *= 2
            res -= A[i];                                // res -= A[i]
            res += A[n - 1 - i];                         // res += A[~i]
            res %= MOD;
        }
        res %= MOD; if (res < 0) res += MOD;            // 与 Python 取模对齐，结果非负
        return (int)res;
    }
};
