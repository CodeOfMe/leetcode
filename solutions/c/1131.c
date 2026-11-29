// 1131. Maximum Absolute Sum of Any Expression
#include "common.h"

// 展开绝对值后，最大差等价于四种线性组合各自 max-min 的最大值。
int maxAbsValExpr(int* arr1, int arr1Size, int* arr2, int arr2Size) {
    int n = arr1Size;
    int l1min = INT_MAX, l1max = INT_MIN;
    int l2min = INT_MAX, l2max = INT_MIN;
    int l3min = INT_MAX, l3max = INT_MIN;
    int l4min = INT_MAX, l4max = INT_MIN;
    for (int i = 0; i < n; i++) {
        int a = arr1[i], b = arr2[i];
        int v1 = a + b + i, v2 = a - b + i, v3 = -a + b + i, v4 = -a - b + i;
        if (v1 < l1min) l1min = v1; if (v1 > l1max) l1max = v1;
        if (v2 < l2min) l2min = v2; if (v2 > l2max) l2max = v2;
        if (v3 < l3min) l3min = v3; if (v3 > l3max) l3max = v3;
        if (v4 < l4min) l4min = v4; if (v4 > l4max) l4max = v4;
    }
    int r1 = l1max - l1min, r2 = l2max - l2min, r3 = l3max - l3min, r4 = l4max - l4min;
    int res = r1;
    if (r2 > res) res = r2;
    if (r3 > res) res = r3;
    if (r4 > res) res = r4;
    return res;
}
