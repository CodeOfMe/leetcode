// 1238. Circular Permutation in Binary Representation
#include "common.h"
class Solution {
public:
    vector<int> circularPermutation(int n, int start) {
        // 通过格雷码公式 i ^ (i >> 1) 再与 start 异或，得到从 start 开始的循环排列
        vector<int> res(1 << n);
        for (int i = 0; i < (1 << n); i++) res[i] = start ^ i ^ (i >> 1);
        return res;
    }
};
