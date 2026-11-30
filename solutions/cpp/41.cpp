// 41. First Missing Positive
#include "common.h"
class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        // 排序后从小到大扫描，res 记录当前缺失的最小正整数
        vector<int> s = nums;
        sort(s.begin(), s.end());
        int res = 1;
        for (int num : s) {
            if (num == res) res += 1;
        }
        return res;
    }
};
