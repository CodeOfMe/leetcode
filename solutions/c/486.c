// 486. Predict the Winner
#include "common.h"

// DFS 模拟游戏：l/r 边界，p1/p2 得分，turn 是否为玩家1回合
static int* g_nums;
static int g_n;

static bool dfs(int l, int r, int p1, int p2, int turn) {
    if (l > r) return p1 >= p2;
    if (turn) {
        // 玩家1回合：选左或右，任一能赢即可
        return dfs(l + 1, r, p1 + g_nums[l], p2, 0) || dfs(l, r - 1, p1 + g_nums[r], p2, 0);
    } else {
        // 玩家2回合：必须保证玩家1不能赢
        return dfs(l + 1, r, p1, p2 + g_nums[l], 1) && dfs(l, r - 1, p1, p2 + g_nums[r], 1);
    }
}

bool predictTheWinner(int* nums, int numsSize) {
    g_nums = nums; g_n = numsSize;
    return dfs(0, numsSize - 1, 0, 0, 1);
}
