// 312. Burst Balloons
#include "common.h"

static int* g_nums;        // The expanded array after padding with 1 at both ends and removing 0s
static int* g_memo;        // Memo table, an n*n matrix, initialized to -1
static int g_n;

// Interval DP: the maximum coins obtainable by bursting all balloons strictly between l and r
static int dfs(int l, int r) {
    // Base case: with only two elements there is no balloon to burst
    if (r - l == 1) return 0;

    // If the subproblem hasn't been solved, try all possible pivot points to compute and record into the memo
    if (g_memo[l * g_n + r] == -1) {
        int best = 0;
        for (int i = l + 1; i < r; i++) {
            int val = g_nums[l] * g_nums[i] * g_nums[r] + dfs(l, i) + dfs(i, r);
            if (val > best) best = val;
        }
        g_memo[l * g_n + r] = best;
    }
    return g_memo[l * g_n + r];
}

int maxCoins(int* nums, int numsSize) {
    g_nums = (int*)malloc(sizeof(int) * (numsSize + 2));
    int m = 0;
    g_nums[m++] = 1;                       // Pad 1 at the start
    for (int i = 0; i < numsSize; i++)
        if (nums[i]) g_nums[m++] = nums[i]; // Remove 0s
    g_nums[m++] = 1;                       // Pad 1 at the end
    g_n = m;

    g_memo = (int*)malloc(sizeof(int) * m * m);
    for (int i = 0; i < m * m; i++) g_memo[i] = -1;

    int ans = dfs(0, m - 1);   // Enumerate all cases of bursting balloons from the first to the last
    free(g_nums); free(g_memo);
    return ans;
}
