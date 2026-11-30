// 974. Subarray Sums Divisible by K
#include "common.h"
class Solution {
public:
    int subarraysDivByK(vector<int>& A, int K) {
        // 前缀和取模计数，注意把负余数调整成非负以对齐 Python。
        vector<int> cnt(K, 0);
        int res = 0, sm = 0;
        cnt[0] = 1;
        for (int a : A) {
            sm = ((sm + a) % K + K) % K;
            res += ++cnt[sm] - 1;
        }
        return res;
    }
};
