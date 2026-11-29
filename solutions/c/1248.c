// 1248. Count Number of Nice Subarrays
#include "common.h"

// 构建奇数下标列表，前后加哨兵 -1 与 numsSize。
// 对每个恰好含 k 个奇数的窗口，左边界可选数 * 右边界可选数 累加。
int numberOfSubarrays(int* nums, int numsSize, int k) {
    int* odds = (int*)malloc(sizeof(int) * (numsSize + 2));
    int len = 0;
    odds[len++] = -1;
    for (int i = 0; i < numsSize; i++)
        if (nums[i] % 2 == 1) odds[len++] = i;
    odds[len++] = numsSize;

    int ans = 0;
    for (int j = k; j < len - 1; j++)
        ans += (odds[j - k + 1] - odds[j - k]) * (odds[j + 1] - odds[j]);
    free(odds);
    return ans;
}
