// 462. Minimum Moves to Equal Array Elements II
#include "common.h"

class Solution {
public:
    // 排序后取中位数 m = nums[(n-1)/2]，答案是所有元素到中位数的距离之和
    int minMoves2(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int m = nums[(nums.size() - 1) / 2];
        long long res = 0;
        for (int num : nums) res += llabs((long long)num - m);
        return (int)res;
    }
};
