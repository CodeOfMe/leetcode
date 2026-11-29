// 31. Next Permutation
#include "common.h"
class Solution {
public:
    // 从后向前找第一个可比位置 l，再找比它大的最右元素 r 交换，剩余部分排序
    void nextPermutation(vector<int>& nums) {
        bool perm = false;
        int l = (int)nums.size() - 2;

        while (l >= 0) {
            int r = (int)nums.size() - 1;
            // 找比 nums[l] 大的最右元素
            while (l < r && nums[r] <= nums[l]) r--;

            if (r <= l) {
                l--;
            } else {
                // 交换 l 与 r，并把 l+1 之后的部分排序得到下一个排列
                swap(nums[l], nums[r]);
                sort(nums.begin() + l + 1, nums.end());
                perm = true;
                break;
            }
        }

        if (!perm) sort(nums.begin(), nums.end());
    }
};
