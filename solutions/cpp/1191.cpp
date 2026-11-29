// 1191. K-Concatenation Maximum Sum
#include "common.h"
class Solution {
public:
    // Kadane 算法：最大子数组和（允许空子数组，故下界为 0）
    long long kadane(const vector<int>& arr) {
        long long res = 0, cur = 0;
        for (int num : arr) {
            cur = max((long long)num, (long long)num + cur);
            res = max(res, cur);
        }
        return res;
    }

    int kConcatenationMaxSum(vector<int>& arr, int k) {
        const long long mod = 1000000007LL;
        if (k <= 1) return kadane(arr) % mod;
        // 数组元素总和，取 max(sum, 0)
        long long sum = 0;
        for (int x : arr) sum += x;
        sum = max(sum, 0LL);
        // 拼接两次的数组
        vector<int> doubled = arr;
        doubled.insert(doubled.end(), arr.begin(), arr.end());
        return ((k - 2) * sum + kadane(doubled)) % mod;
    }
};
