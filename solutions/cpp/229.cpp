// 229. Majority Element II
#include "common.h"
class Solution {
public:
    // 摩尔投票法找出现次数超过 n/3 的元素（最多两个候选），再用 count 验证
    vector<int> majorityElement(vector<int>& nums) {
        int c1 = 0, c2 = 1, cnt1 = 0, cnt2 = 0;
        for (int num : nums) {
            if (num == c1) cnt1++;
            else if (num == c2) cnt2++;
            else if (cnt1 == 0) { c1 = num; cnt1 = 1; }
            else if (cnt2 == 0) { c2 = num; cnt2 = 1; }
            else { cnt1--; cnt2--; }
        }
        auto count = [&](int x) {
            int c = 0;
            for (int v : nums) if (v == x) c++;
            return c;
        };
        vector<int> res;
        if (count(c1) > (int)nums.size() / 3) res.push_back(c1);
        if (count(c2) > (int)nums.size() / 3) res.push_back(c2);
        return res;
    }
};
