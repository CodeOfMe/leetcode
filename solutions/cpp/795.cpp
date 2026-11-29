// 795. Number of Subarrays with Bounded Maximum
#include "common.h"
class Solution {
public:
    // res: 结果；start: 最近一个 >R 元素的位置；diff: 以当前 i 结尾的合法子数组数
    int numSubarrayBoundedMax(vector<int>& A, int L, int R) {
        long long res = 0;
        int start = -1, diff = 0;
        for (int i = 0; i < (int)A.size(); i++) {
            if (L <= A[i] && A[i] <= R) {
                // 当前元素在范围内：更新连续有效长度并累加结果
                diff = i - start;
                res += i - start;
            } else if (A[i] > R) {
                // 超过上界：重置起始位置与计数器
                diff = 0;
                start = i;
            } else {
                // 低于下界：沿用当前的连续有效长度
                res += diff;
            }
        }
        return (int)res;
    }
};
