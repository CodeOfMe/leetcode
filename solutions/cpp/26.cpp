// 26. Remove Duplicates from Sorted Array
#include "common.h"
class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        // 逆向遍历，删除相邻相等的元素，返回删除的元素个数（与原 Python 语义一致）
        int n = (int)nums.size();
        // 从倒数第二个元素开始向前检查相邻两个元素是否相等，相等则删除该元素
        for (int i = n - 1; i >= 1; i--) {
            if (i < (int)nums.size() && nums[i] == nums[i - 1]) {
                nums.erase(nums.begin() + i); // 删除索引 i 处的元素
            }
        }
        return n - (int)nums.size(); // 返回删除的元素个数
    }
};
