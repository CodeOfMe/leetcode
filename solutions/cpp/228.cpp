// 228. Summary Ranges
#include "common.h"
class Solution {
public:
    // 用 [start,end] 维护一个连续区间，断开时结算，末尾再结算一次
    vector<string> summaryRanges(vector<int>& nums) {
        vector<string> res;
        if (nums.empty()) return res;
        long long s0 = nums[0], s1 = 0;
        bool has1 = false;
        auto fmt = [&]() -> string {
            if (has1) return to_string(s0) + "->" + to_string(s1);
            return to_string(s0);
        };
        for (int i = 0; i < (int)nums.size(); i++) {
            long long num = nums[i];
            if (i > 0 && (long long)nums[i - 1] == num - 1) {
                s1 = num; has1 = true;
            } else if (i > 0) {
                res.push_back(fmt());
                s0 = num; has1 = false;
            }
            if (i == (int)nums.size() - 1) res.push_back(fmt());
        }
        return res;
    }
};
