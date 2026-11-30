// 456. 132 Pattern
#include "common.h"
class Solution {
public:
    // 逆序遍历，单调栈维护 s3（被弹出的最大值），当前元素小于 s3 即找到 132 模式
    bool find132pattern(vector<int>& nums) {
        vector<int> st;
        long long s3 = LLONG_MIN;
        for (int i = (int)nums.size() - 1; i >= 0; i--) {
            long long x = nums[i];
            if (x < s3) return true;
            while (!st.empty() && st.back() < nums[i]) { s3 = st.back(); st.pop_back(); }
            st.push_back(nums[i]);
        }
        return false;
    }
};
