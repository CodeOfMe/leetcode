// 907. Sum of Subarray Minimums
#include "common.h"

// 单调栈：对每个元素 cur，找出它作为最小值的子数组个数。
// 前后加哨兵（取 INT_MIN，等价于 Python 的 -inf，因 A[i] >= 1）。
// 当当前值小于栈顶时弹出栈顶 cur，其贡献为 A[cur] * (i - cur) * (cur - 新栈顶)。
// 累加用 long long 防溢出，最后对 1e9+7 取模。
int sumSubarrayMins(int* A, int ASize) {
    const long long MOD = 1000000007LL;
    int m = ASize + 2;
    int *ext = (int*)malloc(sizeof(int) * m);
    ext[0] = INT_MIN;
    for (int i = 0; i < ASize; i++) ext[i + 1] = A[i];
    ext[m - 1] = INT_MIN;

    long long res = 0;
    int *stack = (int*)malloc(sizeof(int) * m);
    int top = 0;

    for (int i = 0; i < m; i++) {
        while (top > 0 && ext[stack[top - 1]] > ext[i]) {
            int cur = stack[--top];
            res += (long long)ext[cur] * (i - cur) * (cur - stack[top - 1]);
        }
        stack[top++] = i;
    }

    free(ext);
    free(stack);
    return (int)(res % MOD);
}
