// 54. Spiral Matrix
#include "common.h"

// 递归 DFS 模拟螺旋遍历，seen 记录已访问格子
static int m_, n_;
static int** mat_;
static bool* seen_;
static int* res_;
static int rsz_;

static inline bool visited(int i, int j) { return seen_[i * n_ + j]; }
static inline void mark(int i, int j) { seen_[i * n_ + j] = true; }

static void dfs(int i, int j, int d) {
    mark(i, j);
    res_[rsz_++] = mat_[i][j];

    if (d == 0) {            // 右
        if (j + 1 < n_ && !visited(i, j + 1)) dfs(i, j + 1, d);
        else if (i + 1 < m_ && !visited(i + 1, j)) dfs(i + 1, j, 1); // 下
    } else if (d == 1) {     // 下
        if (i + 1 < m_ && !visited(i + 1, j)) dfs(i + 1, j, d);
        else if (j - 1 >= 0 && !visited(i, j - 1)) dfs(i, j - 1, 2); // 左
    } else if (d == 2) {     // 左
        if (j - 1 >= 0 && !visited(i, j - 1)) dfs(i, j - 1, d);
        else if (i - 1 >= 0 && !visited(i - 1, j)) dfs(i - 1, j, 3); // 上
    } else {                 // 上
        if (i - 1 >= 0 && !visited(i - 1, j)) dfs(i - 1, j, d);
        else if (j + 1 < n_ && !visited(i, j + 1)) dfs(i, j + 1, 0);
    }
}

int* spiralOrder(int** matrix, int matrixSize, int* matrixColSize, int* returnSize) {
    if (matrixSize == 0) { *returnSize = 0; return (int*)malloc(0); }
    m_ = matrixSize; n_ = matrixColSize[0]; mat_ = matrix;
    seen_ = (bool*)calloc(m_ * n_, sizeof(bool));
    res_ = (int*)malloc(sizeof(int) * (m_ * n_));
    rsz_ = 0;

    dfs(0, 0, 0); // 从 (0,0) 开始，初始方向为右

    free(seen_);
    *returnSize = rsz_;
    return res_;
}
