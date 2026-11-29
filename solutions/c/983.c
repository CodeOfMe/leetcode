// 983. Minimum Cost For Tickets
#include "common.h"

int mincostTickets(int* days, int daysSize, int* costs, int costsSize) {
    // isDay 标记需要旅行的日子，last 是最后一个旅行日
    bool isDay[366] = {false};
    int last = 0;
    for (int i = 0; i < daysSize; i++) {
        isDay[days[i]] = true;
        if (days[i] > last) last = days[i];
    }
    // dp[i] 表示覆盖到第 i 天的最小花费
    int dp[366] = {0};
    for (int i = 1; i <= last; i++) {
        if (!isDay[i]) {
            dp[i] = dp[i - 1];  // 非旅行日继承前一天
        } else {
            int a = dp[i - 1] + costs[0];
            int b = dp[i > 7 ? i - 7 : 0] + costs[1];
            int c = dp[i > 30 ? i - 30 : 0] + costs[2];
            int m = a < b ? a : b;
            if (c < m) m = c;
            dp[i] = m;
        }
    }
    return dp[last];
}
