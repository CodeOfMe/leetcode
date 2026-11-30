// 667. Beautiful Arrangement II
#include "common.h"

// 构造 1..n 的排列，使相邻元素之差恰好覆盖 k 个不同值
int* constructArray(int n, int k, int* returnSize) {
    int *res = (int *)malloc(sizeof(int) * n);
    *returnSize = n;
    int left = 0, right = n + 1;
    for (int i = 0; i < n; i++) {
        // k 用完后按奇偶性填充剩余递增/递减序列
        if (k == 1) {
            if (i % 2 == 0) {
                while (i < n) { right--; res[i] = right; i++; }
            } else {
                while (i < n) { left++; res[i] = left; i++; }
            }
            return res;
        }
        // 否则按奇偶交替取两端，同时减少 k
        if (i % 2 != 0) { right--; res[i] = right; }
        else { left++; res[i] = left; }
        k--;
    }
    return res;
}
