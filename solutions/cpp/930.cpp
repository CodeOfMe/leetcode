// 930. Binary Subarrays With Sum
#include "common.h"
class Solution {
public:
    // 用哈希表记录前缀和出现次数，累加和为 goal 的连续子数组数量
    int numSubarraysWithSum(vector<int>& A, int goal) {
        unordered_map<int, int> sums;   // 前缀和出现次数
        int res = 0, sm = 0;
        for (int a : A) {
            sm += a;
            res += sums[sm - goal] + (sm == goal);
            sums[sm] += 1;
        }
        return res;
    }
};
