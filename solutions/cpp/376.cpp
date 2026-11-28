// 376. Wiggle Subsequence
#include "common.h"
class Solution {
public:
    // 摆动子序列：统计相邻差符号交替变化的次数（忽略相等）
    int wiggleMaxLength(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) {
            if (n == 0) return 0;
            if (n == 1) return 1;
            return nums[0] == nums[1] ? 1 : 2;
        }
        // inc: 上一次差的方向，1 升 -1 降 0 未确定
        int inc = 0;
        if (nums[0] != nums[1]) inc = nums[0] < nums[1] ? 1 : -1;
        int cnt = inc ? 2 : 1;
        for (int i = 2; i < n; i++) {
            int dir = nums[i - 1] < nums[i] ? 1 : -1;
            if (nums[i - 1] != nums[i] && (inc == 0 || inc != dir)) {
                inc = dir;
                cnt++;
            }
        }
        return cnt;
    }
};
