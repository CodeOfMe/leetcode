// 746. Min Cost Climbing Stairs
#include "common.h"

// 动态规划：从第三个台阶起，cost[i] 累加到达该台阶的最小代价（原地更新省空间）。
// 最后返回倒数两个台阶的较小值，因为可从倒数第一或倒数第二跳到顶。
int minCostClimbingStairs(int* cost, int costSize) {
    for (int i = 2; i < costSize; i++) {
        cost[i] += (cost[i - 1] < cost[i - 2] ? cost[i - 1] : cost[i - 2]);
    }
    int a = cost[costSize - 1], b = cost[costSize - 2];
    return a < b ? a : b;
}
