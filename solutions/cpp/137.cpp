// 137. Single Number II
#include "common.h"
class Solution {
public:
    // 数学法：(去重和 * 3 - 原和) / 2。结果恒为偶数，普通整除即可，与 Python // 一致。
    int singleNumber(vector<int>& nums) {
        unordered_set<int> st;
        long long sumSet = 0, sumAll = 0;
        for (int v : nums) {
            sumAll += v;
            if (st.insert(v).second) sumSet += v;
        }
        return (int)((sumSet * 3 - sumAll) / 2);
    }
};
