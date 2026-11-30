// 334. Increasing Triplet Subsequence
#include "common.h"

class Solution {
public:
    bool increasingTriplet(vector<int>& nums) {
        int n = nums.size();
        vector<char> flag(n);
        vector<int> val(n);

        // 第一遍：标记每个位置前是否有更小值，mn 用 hasMn 表示是否已初始化
        bool hasMn = false; int mn = 0;
        for (int i = 0; i < n; i++) {
            if (!hasMn || nums[i] < mn) { mn = nums[i]; hasMn = true; }
            flag[i] = (mn >= nums[i]) ? 0 : 1;
            val[i] = nums[i];
        }

        // 第二遍：在递增位里维护最小值，找能否再接更大值
        hasMn = false;
        for (int i = 0; i < n; i++) {
            if (flag[i] && (!hasMn || val[i] < mn)) {
                mn = val[i]; hasMn = true;
            } else if (hasMn && mn < val[i]) {
                return true;
            }
        }
        return false;
    }
};
