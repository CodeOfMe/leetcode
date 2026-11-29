// 78. Subsets
#include "common.h"
class Solution {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> res = {{}};
        for (int num : nums) {
            int sz = res.size();
            for (int i = 0; i < sz; i++) {
                vector<int> t = res[i];
                t.push_back(num);
                res.push_back(t);
            }
        }
        return res;
    }
};
