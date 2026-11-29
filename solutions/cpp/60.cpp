// 60. Permutation Sequence
#include "common.h"
class Solution {
public:
    string getPermutation(int n, int k) {
        // 阶乘数系统直接定位第 k 个排列
        vector<int> fact(n + 1, 1);
        for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i;
        vector<int> nums;
        for (int i = 1; i <= n; i++) nums.push_back(i);
        string res;
        k--;
        for (int pos = 0; pos < n; pos++) {
            int idx = k / fact[n - 1 - pos];
            k %= fact[n - 1 - pos];
            res.push_back('0' + nums[idx]);
            nums.erase(nums.begin() + idx);
        }
        return res;
    }
};
