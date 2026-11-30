// 215. Kth Largest Element in an Array
#include "common.h"
class Solution {
public:
    // Python 用 heapq.nlargest(k, nums)[-1]，即第 k 大；排序后取 nums[n-k] 等价
    int findKthLargest(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        return nums[(int)nums.size() - k];
    }
};
