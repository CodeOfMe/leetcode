// 16. 3Sum Closest
#include "common.h"
class Solution {
public:
    int threeSumClosest(vector<int>& nums, int target) {
        // 排序后用双指针找最接近 target 的三数之和
        int res, diff = INT_MAX;   // diff 初始为无穷大
        sort(nums.begin(), nums.end());
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            if (i > 0 && nums[i] == nums[i - 1]) continue;  // 跳过重复元素
            int l = i + 1, r = n - 1;
            while (l < r) {
                int sm = nums[i] + nums[l] + nums[r];
                int d = abs(sm - target);
                if (d < diff) { diff = d; res = sm; }
                if (sm < target) l++;
                else if (sm > target) r--;
                else return res;    // 命中 target，直接返回
            }
        }
        return res;
    }
};
