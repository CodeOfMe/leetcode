// 1250. Check If It Is a Good Array
#include "common.h"
class Solution {
public:
    // 求全数组 GCD；GCD 为 1 则存在整数组合使和为 1（贝祖定理）
    bool isGoodArray(vector<int>& nums) {
        int g = 0;
        for (int x : nums) g = gcd(g, x);
        return g == 1;
    }
};
