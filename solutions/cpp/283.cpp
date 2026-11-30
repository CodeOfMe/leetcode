// 283. Move Zeroes
#include "common.h"
class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        // 把所有 0 移到末尾，非零元素保持原有相对顺序（与原 Python 结果等价）
        int write = 0;
        for (int i = 0; i < (int)nums.size(); i++)
            if (nums[i] != 0) nums[write++] = nums[i];
        while (write < (int)nums.size()) nums[write++] = 0;
    }
};
