// 503. Next Greater Element II
#include "common.h"
class Solution {
public:
    vector<int> nextGreaterElements(vector<int>& nums) {
        // 单调栈 + 遍历两次数组处理环形。stack 存索引，res 初始化为 -1。
        int n = (int)nums.size();
        vector<int> res(n, -1), stack;
        for (int j = 0; j < 2; j++) {
            for (int i = 0; i < n; i++) {
                while (!stack.empty() && nums[stack.back()] < nums[i]) {
                    res[stack.back()] = nums[i];
                    stack.pop_back();
                }
                if (j == 1 && stack.empty()) break;
                stack.push_back(i);
            }
        }
        return res;
    }
};
