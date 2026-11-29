// 473. Matchsticks to Square
#include "common.h"

// 深度优先搜索：index 当前考虑的下标，edge 当前边剩余长度，count 还需完成的边数，used 已用下标
static int* g_nums;
static int g_n, g_l;
static bool* g_used;

static bool dfs(int index, int edge, int count) {
    for (int i = index; i < g_n; i++) {
        if (g_used[i] || edge - g_nums[i] < 0) {
            continue;
        }
        g_used[i] = true; // 对应 Python 的 used | {i}，仅在本次递归期间生效
        bool ok = false;
        if (edge - g_nums[i] > 0 && dfs(i + 1, edge - g_nums[i], count)) {
            ok = true;
        } else if ((edge - g_nums[i] == 0 && (count && dfs(1, g_l, count - 1))) || !count) {
            // 还原 Python 的运算符优先级：(A and B) or (not count)
            ok = true;
        }
        if (ok) return true;
        g_used[i] = false; // 回溯：Python 里 used 本身不被修改
    }
    return false;
}

bool makesquare(int* nums, int numsSize) {
    int sm = 0;
    for (int i = 0; i < numsSize; i++) sm += nums[i];
    if (numsSize < 4 || sm % 4 != 0) return false;
    g_l = sm / 4;
    // 降序排序，便于剪枝
    for (int i = 0; i < numsSize; i++)
        for (int j = i + 1; j < numsSize; j++)
            if (nums[j] > nums[i]) { int t = nums[i]; nums[i] = nums[j]; nums[j] = t; }
    if (nums[0] > g_l) return false;
    g_nums = nums; g_n = numsSize;
    g_used = (bool*)calloc(numsSize > 0 ? numsSize : 1, sizeof(bool));
    g_used[0] = true;
    bool a = (nums[0] == g_l) && dfs(1, g_l, 1);
    bool res = a || dfs(1, g_l - nums[0], 2);
    free(g_used);
    return res;
}
