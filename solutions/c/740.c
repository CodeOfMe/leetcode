// 740. Delete and Earn
#include "common.h"

static int cmpInt(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int deleteAndEarn(int* nums, int numsSize) {
    // 统计每个数字的出现次数，初始化动态规划数组 dp 和最大值数组 maxs
    if (numsSize == 0) return 0;

    // 复制并排序，去重得到 unique 且有序的 nums 列表
    int* tmp = (int*)malloc(sizeof(int) * numsSize);
    memcpy(tmp, nums, sizeof(int) * numsSize);
    qsort(tmp, numsSize, sizeof(int), cmpInt);

    int* uniq = (int*)malloc(sizeof(int) * numsSize);
    int* cnt = (int*)malloc(sizeof(int) * numsSize);
    int m = 0;
    for (int i = 0; i < numsSize; i++) {
        if (m == 0 || tmp[i] != uniq[m - 1]) { uniq[m] = tmp[i]; cnt[m] = 1; m++; }
        else cnt[m - 1]++;
    }
    free(tmp);

    // 如果数字少于两个，直接返回第一个数的累积值
    if (m < 2) {
        int r = m == 0 ? 0 : uniq[0] * cnt[0];
        free(uniq); free(cnt);
        return r;
    }

    int* dp = (int*)malloc(sizeof(int) * m);
    int* maxs = (int*)malloc(sizeof(int) * m);

    for (int i = 0; i < m; i++) {
        dp[i] = uniq[i] * cnt[i];  // 当前数字累积值

        if (i >= 2) {
            if (uniq[i - 1] < uniq[i] - 1)   // 检查是否可以累加
                dp[i] += maxs[i - 1];
            else
                dp[i] += maxs[i - 2];
            maxs[i] = dp[i] > maxs[i - 1] ? dp[i] : maxs[i - 1];  // 更新最大值
        } else if (i) {
            if (uniq[i - 1] < uniq[i] - 1)   // 检查是否可以累加
                dp[i] += dp[i - 1];
            maxs[i] = dp[i] > dp[i - 1] ? dp[i] : dp[i - 1];
        } else {
            maxs[i] = dp[i];  // 初始化第一个位置的最大值
        }
    }

    int result = dp[m - 1] > dp[m - 2] ? dp[m - 1] : dp[m - 2];  // 返回最后两个中的较大者
    free(uniq); free(cnt); free(dp); free(maxs);
    return result;
}
