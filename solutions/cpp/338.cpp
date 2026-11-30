// 338. Counting Bits
#include "common.h"

class Solution {
public:
    // 计算 0 到 num 之间每个数的二进制表示中 1 的个数
    vector<int> countBits(int n) {
        vector<int> res(n + 1);
        for (int i = 0; i <= n; i++) {
            int cnt = 0, x = i;
            while (x) { cnt += x & 1; x >>= 1; }  // 统计二进制中 1 的个数
            res[i] = cnt;
        }
        return res;
    }
};
