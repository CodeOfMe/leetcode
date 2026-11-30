// 448. Find All Numbers Disappeared in an Array
#include "common.h"

class Solution {
public:
    // 集合差等价：把出现过的标记，收集 1..n 中缺失的
    vector<int> findDisappearedNumbers(vector<int>& nums) {
        int n = (int)nums.size();
        vector<bool> seen(n + 1, false);
        for (int x : nums) seen[x] = true;
        vector<int> res;
        for (int x = 1; x <= n; x++) if (!seen[x]) res.push_back(x);
        return res;
    }
};
