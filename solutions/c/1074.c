// 1074. Number of Submatrices That Sum to Target
#include "common.h"

// 开放寻址哈希表，记录前缀和出现次数
typedef struct { long long key; int val; } HEntry1074;
static HEntry1074 htab1074[4096];

static long long h1074(long long k) { return ((k % 4096) + 4096) % 4096; }

static int hget(long long k) {
    long long p = h1074(k);
    while (htab1074[p].val != 0) {
        if (htab1074[p].key == k) return htab1074[p].val;
        p = (p + 1) % 4096;
    }
    return 0;
}
static void hinc(long long k) {
    long long p = h1074(k);
    while (htab1074[p].val != 0) {
        if (htab1074[p].key == k) { htab1074[p].val++; return; }
        p = (p + 1) % 4096;
    }
    htab1074[p].key = k; htab1074[p].val = 1;
}

int numSubmatrixSumTarget(int** matrix, int matrixSize, int* matrixColSize, int target) {
    int m = matrixSize, n = matrixColSize[0];

    // 对每一行进行前缀和优化
    for (int r = 0; r < m; r++)
        for (int i = 1; i < n; i++)
            matrix[r][i] += matrix[r][i - 1];

    int res = 0;
    // 遍历所有可能的子矩阵列范围
    for (int left = 0; left < n; left++) {
        for (int right = left; right < n; right++) {
            // 清空哈希表，记录前缀和出现次数，初始 {0:1}
            for (int i = 0; i < 4096; i++) { htab1074[i].key = 0; htab1074[i].val = 0; }
            hinc(0);
            long long cur = 0; // 当前子矩阵的累计和

            // 遍历所有行
            for (int r = 0; r < m; r++) {
                // 计算当前子矩形单行的和
                cur += matrix[r][right] - (left ? matrix[r][left - 1] : 0);
                // 利用哈希表快速查找是否存在满足条件的前缀和
                res += hget(cur - target);
                hinc(cur); // 更新哈希表
            }
        }
    }
    return res;
}
