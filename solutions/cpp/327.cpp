// 327. 区间和的个数
#include "common.h"
class Solution {
public:
    int countRangeSum(vector<int>& nums, int lower, int upper) {
        // 维护一个有序的前缀和数组 sums，初始含 0
        vector<long long> sums;
        sums.push_back(0);
        long long sm = 0, res = 0;

        for (int num : nums) {
            sm += num;
            // 统计区间和落在 [lower, upper] 内的子数组个数，用二分查找加速
            // bisect_right(sums, sm - lower) - bisect_left(sums, sm - upper)
            long long r = upper_bound(sums.begin(), sums.end(), sm - (long long)lower) - sums.begin();
            long long l = lower_bound(sums.begin(), sums.end(), sm - (long long)upper) - sums.begin();
            res += r - l;

            // 把新的前缀和插入有序数组，保持有序（bisect.insort）
            sums.insert(lower_bound(sums.begin(), sums.end(), sm), sm);
        }
        return (int)res;
    }
};
