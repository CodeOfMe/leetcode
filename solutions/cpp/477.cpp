// 477. Total Hamming Distance
#include "common.h"
class Solution {
public:
    // 统计每个二进制位上 1 的个数 ones[i]，每个位贡献 ones[i]*(n-ones[i])
    int totalHammingDistance(vector<int>& nums) {
        vector<int> ones(32, 0);
        int n = (int)nums.size();
        for (int num : nums) {
            unsigned int v = (unsigned int)num;
            for (int b = 0; v > 0; b++) {
                if (v & 1u) ones[b] += 1;
                v >>= 1;
            }
        }
        int res = 0;
        for (int one : ones) res += one * (n - one);
        return res;
    }
};
