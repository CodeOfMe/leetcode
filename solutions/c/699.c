// 699. Falling Squares
#include "common.h"

// 维护一个按左边界有序的位置数组 pos 与对应高度数组 height
// 每个新方块用二分定位其覆盖区间，取区间内最大高度加边长作为新高度
static int lowerBound(int* pos, int len, int x) {
    int lo = 0, hi = len;
    while (lo < hi) { int mid = (lo + hi) / 2; if (pos[mid] < x) lo = mid + 1; else hi = mid; }
    return lo;
}
static int upperBound(int* pos, int len, int x) {
    int lo = 0, hi = len;
    while (lo < hi) { int mid = (lo + hi) / 2; if (pos[mid] <= x) lo = mid + 1; else hi = mid; }
    return lo;
}

int* fallingSquares(int** positions, int positionsSize, int* positionsColSize, int* returnSize) {
    (void)positionsColSize;
    int* res = (int*)malloc(sizeof(int) * positionsSize);
    *returnSize = positionsSize;
    // 初始 pos=[0], height=[0]
    int cap = 2 * positionsSize + 4;
    int* pos = (int*)malloc(sizeof(int) * cap);
    int* height = (int*)malloc(sizeof(int) * cap);
    int len = 1;
    pos[0] = 0; height[0] = 0;
    int max_h = 0;

    for (int t = 0; t < positionsSize; t++) {
        int left = positions[t][0], side = positions[t][1];
        int i = upperBound(pos, len, left);            // bisect_right(pos, left)
        int j = lowerBound(pos, len, left + side);     // bisect_left(pos, left+side)
        int high = 0;
        for (int a = i - 1; a < j; a++) if (height[a] > high) high = height[a];
        if (i - 1 >= j) high = 0;  // 空区间 (Python: or [0])
        high += side;

        // 用 [left, left+side] 替换区间 [i, j)
        int nlen = len - (j - i) + 2;
        int lastH = height[j - 1];  // 先保存旧 height[j-1]，避免被后段拷贝覆盖
        // 先处理后段
        for (int a = nlen - 1; a >= i + 2; a--)
            pos[a] = pos[a - 2 + (j - i)], height[a] = height[a - 2 + (j - i)];
        pos[i] = left; height[i] = high;
        pos[i + 1] = left + side; height[i + 1] = lastH;
        len = nlen;

        if (high > max_h) max_h = high;
        res[t] = max_h;
    }
    free(pos); free(height);
    return res;
}
