// 46. Permutations
#include "common.h"
class Solution {
public:
    // Python 版直接用 itertools.permutations。这里用标准回溯法生成全部排列。
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> res;
        sort(nums.begin(), nums.end());
        do {
            res.push_back(nums);
        } while (next_permutation(nums.begin(), nums.end()));
        return res;
    }
};
