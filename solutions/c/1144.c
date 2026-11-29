// 1144. Reduce Array Size to The Half / Make Array Zigzag
#include "common.h"

// 对每个元素计算把它变成 zigzag 所需的移动次数：
// moves[i] = max(0, N[i] - min(左右邻居) + 1)。
// 答案取偶数位之和与奇数位之和的较小者。
int movesToMakeZigzag(int* N, int NSize) {
    int* moves = (int*)malloc(sizeof(int) * NSize);
    for (int i = 0; i < NSize; i++) {
        int mn = INT_MAX; // 左右邻居的最小值
        bool has = false;
        if (i - 1 >= 0 && N[i - 1] < mn) { mn = N[i - 1]; has = true; }
        if (i + 1 < NSize && N[i + 1] < mn) { mn = N[i + 1]; has = true; }
        int v = has ? (N[i] - mn + 1) : 0; // 无邻居则无需移动
        moves[i] = v > 0 ? v : 0;
    }
    int even = 0, odd = 0;
    for (int i = 0; i < NSize; i++) {
        if (i % 2 == 0) even += moves[i];
        else odd += moves[i];
    }
    free(moves);
    return even < odd ? even : odd;
}
