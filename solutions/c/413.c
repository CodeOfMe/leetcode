// 413. Arithmetic Slices
#include "common.h"

// 统计等差子数组个数。Python 版在末尾追加 inf 作为哨兵以闭合最后一段，
// 这里用 i == n 的分支模拟该哨兵。
int numberOfArithmeticSlices(int* A, int ASize) {
    if (ASize < 3) return 0;
    int n = ASize;
    long long d = (long long)A[1] - A[0];
    int l = 0;
    long long res = 0;
    for (int i = 2; i <= n; i++) {
        if (i == n || d != (long long)A[i] - A[i - 1]) {
            long long diff = i - l - 2;
            if (diff > 0) res += diff * (diff + 1) / 2;
            if (i < n) { d = (long long)A[i] - A[i - 1]; l = i - 1; }
        }
    }
    return (int)res;
}
