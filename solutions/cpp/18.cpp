// 18. 4Sum
#include "common.h"
class Solution {
public:
    // 排序后双层循环 + 双指针，用 set 去重（忠实还原 Python）
    vector<vector<int>> fourSum(vector<int>& nums, int target) {
        vector<vector<int>> res;
        set<array<int, 4>> res_set;
        sort(nums.begin(), nums.end());
        int n = nums.size();
        for (int i = 0; i < n - 1; i++) {
            if (i > 0 && nums[i] == nums[i - 1]) continue;  // 跳过重复元素
            for (int j = i + 1; j < n; j++) {
                int l = j + 1, r = n - 1;
                while (l < r) {
                    long long sm = (long long)nums[i] + nums[j] + nums[l] + nums[r];
                    if (sm < target) l++;
                    else if (sm > target) r--;
                    else {
                        array<int, 4> t = {nums[i], nums[j], nums[l], nums[r]};
                        if (!res_set.count(t)) {
                            res_set.insert(t);
                            res.push_back({nums[i], nums[j], nums[l], nums[r]});
                        }
                        l++; r--;
                    }
                }
            }
        }
        return res;
    }
};
