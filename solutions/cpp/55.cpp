// 55. Jump Game
#include "common.h"
class Solution {
public:
    bool canJump(vector<int>& nums) {
        // i 当前位置，mx 当前能到达的最大索引
        int i = 0, mx = 0, n = (int)nums.size();
        while (i < n && i <= mx) {
            if (nums[i] + i >= n - 1) return true;
            mx = max(mx, i + nums[i]);
            i += 1;
        }
        return false;
    }
};
