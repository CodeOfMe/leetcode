// 583. Delete Operation for Two Strings
#include "common.h"

int minDistance(char* w1, char* w2) {
    int m = (int)strlen(w1), n = (int)strlen(w2);
    // 创建动态规划表
    int* dp = (int*)malloc(sizeof(int) * (size_t)(m + 1) * (size_t)(n + 1));
    #define DP(i, j) dp[(size_t)(i) * (size_t)(n + 1) + (size_t)(j)]

    // 初始化边界条件
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0 || j == 0) {
                DP(i, j) = i + j;
            } else if (w1[i - 1] == w2[j - 1]) {
                // 如果字符相同，不需要编辑操作
                DP(i, j) = DP(i - 1, j - 1);
            } else {
                // 计算插入或删除的最小编辑距离
                int a = DP(i, j - 1) + 1;
                int b = DP(i - 1, j) + 1;
                DP(i, j) = a < b ? a : b;
            }
        }
    }
    int ans = DP(m, n);
    free(dp);
    return ans;
}
