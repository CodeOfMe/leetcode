// 719. Find K-th Smallest Pair Distance
#include "common.h"
class Solution {
public:
    // 计算差值不超过 value 的对数：对每个 i，用二分找第一个 > array[i]+value 的位置（从 i 起），
    // 减去 i+1 得到满足条件的对数。忠实还原 Python 的 bisect_right 思路。
    int countPairsLTE(vector<int>& a, int value) {
        int n = a.size(), total = 0;
        for (int i = 0; i < n; i++) {
            // upper_bound 在 [i, n) 中第一个 > a[i]+value 的下标
            auto it = upper_bound(a.begin() + i, a.end(), a[i] + value);
            total += (int)(it - a.begin()) - i - 1;
        }
        return total;
    }

    int smallestDistancePair(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        // low 取相邻元素最小差值，high 取整个数组最大差值
        int low = INT_MAX;
        for (int i = 0; i + 1 < n; i++) low = min(low, nums[i + 1] - nums[i]);
        int high = nums[n - 1] - nums[0];
        // 二分查找：找最小的 mid 使差值不超过 mid 的对数 >= k
        while (low < high) {
            int mid = low + (high - low) / 2;
            if (countPairsLTE(nums, mid) < k) low = mid + 1;
            else high = mid;
        }
        return low;
    }
};
