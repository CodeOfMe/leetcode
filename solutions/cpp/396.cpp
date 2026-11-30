// 396. Rotate Function
#include "common.h"

class Solution {
public:
    // 计算数组 A 的最大旋转函数值。
    // 1. 先求元素总和 sm 与初始值 F(0) = sum(i * A[i])。
    // 2. 递推 curr = curr - sm + A[i-1] * n 依次得到 F(1..n-1)，同步更新最大值。
    // 中间量可能超出 int（Python 里是任意精度整数），这里用 long long 计算。
    int maxRotateFunction(vector<int>& A) {
        long long mx = 0, sm = 0;
        for (int i = 0; i < (int)A.size(); i++) {
            sm += A[i];
            mx += (long long)i * A[i];
        }
        long long curr = mx;
        for (int i = 1; i < (int)A.size(); i++) {
            curr = curr - sm + (long long)A[i - 1] * A.size();
            mx = std::max(mx, curr);
        }
        return (int)mx;
    }
};
