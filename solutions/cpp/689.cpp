// 689. Maximum Sum of 3 Non-Overlapping Subarrays
#include "common.h"
class Solution {
public:
    vector<int> maxSumOfThreeSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> single(n);
        // 滑动窗口计算每个起点的子数组和
        int cur = 0;
        for (int i = 0; i < k - 1; i++) cur += nums[i];
        for (int i = k - 1; i < n; i++) {
            cur += nums[i];
            single[i - k + 1] = cur;
            cur -= nums[i - k + 1];
        }
        // double[i] = {两子数组和, 第一个起点, 第二个起点}
        struct P { int sum, a, b; };
        vector<P> dbl(n);
        int bestSum = single[n - k], bestIdx = n - k;
        for (int i = n - k; i >= 2 * k; i--) {
            if (single[i] >= bestSum) { bestSum = single[i]; bestIdx = i; }
            dbl[i - k] = {bestSum + single[i - k], i - k, bestIdx};
        }
        int sc = dbl[n - 2 * k].sum, sa = dbl[n - 2 * k].a, sb = dbl[n - 2 * k].b;
        int sm = 0, ra = 0, rb = 0, rc = 0;
        for (int i = n - 2 * k; i >= k; i--) {
            if (dbl[i].sum >= sc) { sc = dbl[i].sum; sa = dbl[i].a; sb = dbl[i].b; }
            if (single[i - k] + sc >= sm) {
                sm = single[i - k] + sc;
                ra = i - k; rb = sa; rc = sb;
            }
        }
        return {ra, rb, rc};
    }
};
