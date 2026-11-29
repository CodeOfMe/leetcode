// 135. Candy
#include "common.h"

// 两次遍历的 DP：每个孩子至少 1 颗糖
int candy(int* ratings, int ratingsSize) {
    if (ratingsSize == 0) return 0;
    int* dp = (int*)malloc(sizeof(int) * ratingsSize);
    for (int i = 0; i < ratingsSize; i++) dp[i] = 1;

    // 从前向后：评分比前一个高，则糖果数为前一个 +1
    for (int i = 1; i < ratingsSize; i++)
        if (ratings[i] > ratings[i - 1])
            dp[i] = dp[i - 1] + 1;

    // 从后向前：评分比后一个高且糖果数不超过后一个，则重新分配
    for (int i = ratingsSize - 2; i >= 0; i--)
        if (ratings[i] > ratings[i + 1] && dp[i] <= dp[i + 1])
            dp[i] = dp[i + 1] + 1;

    int total = 0;
    for (int i = 0; i < ratingsSize; i++) total += dp[i];
    free(dp);
    return total;
}
