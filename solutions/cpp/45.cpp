// 45. Jump Game II
#include "common.h"
class Solution {
public:
    int jump(vector<int>& nums) {
        // last: 当前这一跳能到达的最远距离; cur: 下一跳能到达的最远; jump: 跳数
        int last = 0, cur = 0, jump = 0, i = 0;
        int n = (int)nums.size();
        while (cur < n - 1) {
            // 遍历当前跳范围内所有点，更新下一跳能到达的最远距离
            while (i <= last) {
                if (i + nums[i] > cur) cur = i + nums[i];
                i++;
            }
            last = cur;
            jump++;
        }
        return jump;
    }
};
