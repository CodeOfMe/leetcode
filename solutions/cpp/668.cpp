// 668. Kth Smallest Number in Multiplication Table
#include "common.h"

class Solution {
public:
    // 二分查找确定乘法表中第 k 小的数
    int kthNumber(int m, int n, int k) {
        int l = 1, r = m * n;
        while (l < r) {
            int mid = (l + r) / 2;
            // 统计 mid 在乘法表中不超过它的个数
            long long cnt = 0;
            for (int i = 1; i <= m; i++) {
                cnt += min(mid / i, n);
            }
            if (cnt < k) l = mid + 1;  // 总数不足 k，mid 太小
            else r = mid;              // 否则收缩右边界
        }
        return l;
    }
};
