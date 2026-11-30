// 268. Missing Number
#include "common.h"
class Solution {
public:
    // 等差数列求和减去实际求和，差值即缺失的数字
    int missingNumber(vector<int>& nums) {
        int n = (int)nums.size();
        long total_sum = (long)n * (n + 1) / 2;  // 0..n 的总和
        long actual_sum = 0;
        for (int x : nums) actual_sum += x;
        return (int)(total_sum - actual_sum);
    }
};
