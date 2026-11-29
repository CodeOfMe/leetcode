// 553. Optimal Division
#include "common.h"
class Solution {
public:
    // 给定除法表达式，加括号使结果最大。规律：a/(b/c/d/...) 最大，故把除首元素外的全部包进括号
    string optimalDivision(vector<int>& nums) {
        int n = nums.size();
        // 只有一个数字，直接返回其字符串形式
        if (n == 1) return to_string(nums[0]);
        // 两个数字，直接 a/b
        if (n == 2) return to_string(nums[0]) + "/" + to_string(nums[1]);
        // 长度大于 2：a/(b/c/d/...)
        string inner;
        for (int i = 1; i < n; i++) {
            if (i > 1) inner += "/";
            inner += to_string(nums[i]);
        }
        return to_string(nums[0]) + "/(" + inner + ")";
    }
};
