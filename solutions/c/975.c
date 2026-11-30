// 975. Odd Even Jump
#include "common.h"

// 单调栈求出每个位置"向上取整(next_higher)"和"向下取整(next_lower)"的下一个索引，
// 再反向 DP 判断从该位置出发奇偶交替跳跃能否到达终点。
// 用 qsort 复刻 Python 里对 [值, 下标] 的排序。
static int* g_A;
static int g_sign; // 1 升序按值升(相同按下标升), -1 按值降
static int cmp_a(const void* x, const void* y) {
    int i = *(int*)x, j = *(int*)y;
    if (g_A[i] != g_A[j]) return g_sign * (g_A[i] < g_A[j] ? -1 : 1);
    return i < j ? -1 : (i > j ? 1 : 0);
}

static void build(int* A, int n, int sign, int* out) {
    g_A = A; g_sign = sign;
    int* order = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) order[i] = i;
    qsort(order, n, sizeof(int), cmp_a);
    int* stack = (int*)malloc(sizeof(int) * n);
    int top = 0;
    for (int t = 0; t < n; t++) {
        int i = order[t];
        while (top > 0 && stack[top - 1] < i) out[stack[--top]] = i;
        stack[top++] = i;
    }
    free(order);
    free(stack);
}

int oddEvenJumps(int* A, int ASize) {
    int n = ASize;
    int* nh = (int*)calloc(n, sizeof(int));
    int* nl = (int*)calloc(n, sizeof(int));
    build(A, n, 1, nh);
    build(A, n, -1, nl);

    int* higher = (int*)calloc(n, sizeof(int));
    int* lower = (int*)calloc(n, sizeof(int));
    higher[n - 1] = 1;
    lower[n - 1] = 1;
    int total = 1;
    for (int i = n - 2; i >= 0; i--) {
        higher[i] = lower[nh[i]];
        lower[i] = higher[nl[i]];
        total += higher[i];
    }
    free(nh); free(nl); free(higher); free(lower);
    return total;
}
