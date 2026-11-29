// 40. Combination Sum II
#include "common.h"
class Solution {
public:
    // 忠实还原 Python 的 dfs：每次从候选列表里移除选中的元素再递归，
    // 用 path 去重保证组合唯一，i>1 且相邻相等时跳过。
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        vector<vector<int>> res;
        vector<int> sorted = candidates;
        sort(sorted.begin(), sorted.end());
        dfs(sorted, target, 0, {}, res);
        return res;
    }

private:
    void dfs(vector<int> nums, int target, int index, vector<int> path, vector<vector<int>>& res) {
        if (target < 0) return;
        if (target == 0) {
            if (find(res.begin(), res.end(), path) == res.end())
                res.push_back(path);
            return;
        }
        for (int i = index; i < (int)nums.size(); i++) {
            if (i > 1 && nums[i] == nums[i - 1]) continue;
            vector<int> sub;
            for (int k = 0; k < (int)nums.size(); k++) if (k != i) sub.push_back(nums[k]);
            vector<int> npath = path;
            npath.push_back(nums[i]);
            dfs(sub, target - nums[i], i, npath, res);
        }
    }
};
