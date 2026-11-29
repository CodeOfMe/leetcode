// 1018. Binary Prefix Divisible By 5
#include "common.h"
class Solution {
public:
    // 逐个前缀判断能否被 5 整除。每步只对 5 取模避免溢出，等价于完整二进制前缀 mod 5。
    vector<bool> prefixesDivBy5(vector<int>& A) {
        int n = A.size();
        vector<bool> res(n);
        int num = 0;
        for (int i = 0; i < n; i++) {
            num = ((num << 1) + A[i]) % 5;
            res[i] = (num % 5 == 0);
        }
        return res;
    }
};
