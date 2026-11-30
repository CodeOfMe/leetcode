// 907. Sum of Subarray Minimums
#include "common.h"
class Solution {
public:
    // 单调栈：对每个元素 cur，找出它作为最小值的子数组个数。
    // 前后加哨兵（取 INT_MIN，等价于 Python 的 -inf，因 A[i] >= 1）。
    // 当当前值小于栈顶时弹出栈顶 cur，其贡献为 A[cur] * (i - cur) * (cur - 新栈顶)。
    // 累加用 long long 防溢出，最后对 1e9+7 取模。
    int sumSubarrayMins(vector<int>& A) {
        const long long MOD = 1000000007LL;
        vector<int> ext;
        ext.push_back(INT_MIN);
        for (int x : A) ext.push_back(x);
        ext.push_back(INT_MIN);

        long long res = 0;
        vector<int> stack;
        for (int i = 0; i < (int)ext.size(); i++) {
            while (!stack.empty() && ext[stack.back()] > ext[i]) {
                int cur = stack.back();
                stack.pop_back();
                res += (long long)ext[cur] * (i - cur) * (cur - stack.back());
            }
            stack.push_back(i);
        }
        return (int)(res % MOD);
    }
};
