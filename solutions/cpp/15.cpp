// 15. 3Sum
#include "common.h"
class Solution {
public:
    // 排序后双指针，配合 set 去重（忠实还原 Python 的 res + res_set 思路）
    vector<vector<int>> threeSum(vector<int>& nums) {
        vector<vector<int>> res;
        set<array<int, 3>> res_set;
        sort(nums.begin(), nums.end());
        int n = nums.size();
        for (int i = 0; i + 2 < n; i++) {
            int l = i + 1, r = n - 1;
            while (l < r) {
                int sm = nums[i] + nums[l] + nums[r];
                if (sm < 0) l++;
                else if (sm > 0) r--;
                else {
                    array<int, 3> t = {nums[i], nums[l], nums[r]};
                    if (!res_set.count(t)) {
                        res_set.insert(t);
                        res.push_back({nums[i], nums[l], nums[r]});
                    }
                    l++; r--;
                }
            }
        }
        return res;
    }
};
