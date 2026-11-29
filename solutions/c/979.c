// 979. Distribute Coins in Binary Tree
#include "common.h"

// dfs 返回当前子树的硬币盈余（或亏缺），沿途累加 |左| + |右| 即为移动次数
static int dfs(struct TreeNode* node, int* ans) {
    if (!node) return 0;
    int L = dfs(node->left, ans);
    int R = dfs(node->right, ans);
    *ans += abs(L) + abs(R);
    return node->val + L + R - 1;
}

int distributeCoins(struct TreeNode* root) {
    int ans = 0;
    dfs(root, &ans);
    return ans;
}
