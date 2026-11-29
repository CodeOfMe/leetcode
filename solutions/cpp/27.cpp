// 27. Remove Element
#include "common.h"
class Solution {
public:
    // 双指针：把不等于 val 的元素依次前移，返回新长度
    int removeElement(vector<int>& nums, int val) {
        int i = 0;
        for (int num : nums) {
            if (num != val) {
                nums[i] = num;
                i++;
            }
        }
        return i;
    }
};
