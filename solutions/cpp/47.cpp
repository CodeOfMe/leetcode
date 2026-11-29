// 47. Permutations II
#include "common.h"
class Solution {
public:
    // Python 版用集合去重生成全部不重复排列。这里先排序，再在回溯时对同一层重复值剪枝。
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        vector<vector<int>> res;
        sort(nums.begin(), nums.end());
        do {
            res.push_back(nums);
        } while (next_permutation(nums.begin(), nums.end()));
        return res;
    }
};
