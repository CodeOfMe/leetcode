// 546. Remove Boxes
#include "common.h"

// 忠实移植 Python 的三维记忆化 DP。memo 用展平的三维数组，大小 n^3
// （LeetCode 约束 n<=100，约 4MB，与 Python 原版 memo = n*n*n 同规模）。
static int* g_A;
static int g_n;
static int* g_memo;   // 索引 ((i*n)+j)*n+k
static int* g_done;   // 标记该 memo 项是否计算过（0 是合法值，不能仅靠 0 判断）

static int dp(int i, int j, int k) {
    if (i > j) return 0;
    int idx = (i * g_n + j) * g_n + k;
    if (g_done[idx]) return g_memo[idx];

    int i0 = i;            // 保存原始 i（与 Python 一致：memo 以原始 i,j,k 为键）
    int m = i;
    // 寻找 A[i] 的连续段并合并进 k
    while (m + 1 <= j && g_A[m + 1] == g_A[i]) m++;
    i = m;
    k = k + m - i0;        // 合并后：新 i = m，新 k = 旧 k + (m - 旧 i)

    int ans = dp(i + 1, j, 0) + (k + 1) * (k + 1);
    // 在 A[i] 与 A[j] 之间插入分界线，寻找相等值以获得更大得分
    for (int m2 = i + 1; m2 <= j; m2++) {
        if (g_A[i] == g_A[m2]) {
            int cand = dp(i + 1, m2 - 1, 0) + dp(m2, j, k + 1);
            if (cand > ans) ans = cand;
        }
    }
    g_done[idx] = 1;
    g_memo[idx] = ans;
    return ans;
}

int removeBoxes(int* boxes, int boxesSize) {
    g_A = boxes;
    g_n = boxesSize;
    if (g_n == 0) return 0;
    long long size = (long long)g_n * g_n * g_n;
    g_memo = (int*)calloc(size, sizeof(int));
    g_done = (int*)calloc(size, sizeof(int));
    int res = dp(0, g_n - 1, 0);
    free(g_memo); free(g_done);
    return res;
}
