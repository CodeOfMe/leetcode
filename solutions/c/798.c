// 798. Smallest Rotation with Highest Score
#include "common.h"

// change 数组做差分：每个 i 对某个旋转 k 贡献 +1 或 -1，前缀和后取最大值下标。
int bestRotation(int* nums, int numsSize) {
    int N = numsSize;
    int* change = (int*)malloc(sizeof(int) * N);
    for (int i = 0; i < N; i++) change[i] = 1;
    for (int i = 0; i < N; i++) {
        int idx = (i - nums[i] + 1) % N;
        if (idx < 0) idx += N;  // Python 的 % 结果非负
        change[idx] -= 1;
    }
    for (int i = 1; i < N; i++) change[i] += change[i - 1];
    int best = 0;
    for (int i = 1; i < N; i++) if (change[i] > change[best]) best = i;
    free(change);
    return best;
}
