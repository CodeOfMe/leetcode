// 80. Remove Duplicates from Sorted Array II
#include "common.h"
class Solution {
public:
    // 允许每个值最多重复两次：i 是写指针，j 是读指针。
    int removeDuplicates(vector<int>& nums) {
        int i = 2;
        for (int j = 2; j < (int)nums.size(); j++) {
            if (nums[i - 2] != nums[j]) {
                nums[i] = nums[j];
                i++;
            }
        }
        return min(i, (int)nums.size());
    }
};
