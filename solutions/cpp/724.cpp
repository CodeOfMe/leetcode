// 724. Find Pivot Index
#include "common.h"
class Solution {
public:
    int pivotIndex(vector<int>& nums) {
        int sm = accumulate(nums.begin(), nums.end(), 0);  // 整个数组元素之和
        int cur = 0;  // 当前累积和
        for (int i = 0; i < (int)nums.size(); i++) {
            // 当前累积和等于右侧剩余总和时，返回索引 i
            if (cur == sm - cur - nums[i]) return i;
            cur += nums[i];  // 更新当前累积和
        }
        return -1;  // 没有找到平衡索引
    }
};
