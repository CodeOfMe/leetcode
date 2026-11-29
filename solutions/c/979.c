// 979. Distribute Coins in Binary Tree
#include "common.h"

// DFS 返回当前子树需要向外送出（或需要补足）的硬币数
static int dfs(struct TreeNode* node, int* ans) {
    if (!node) return 0;
    int L = dfs(node->left, ans);
    int R = dfs(node->right, ans);
    *ans += (L < 0 ? -L : L) + (R < 0 ? -R : R);
    return node->val + L + R - 1;
}

int distributeCoins(struct TreeNode* root) {
    int ans = 0;
    dfs(root, &ans);
    return ans;
}
