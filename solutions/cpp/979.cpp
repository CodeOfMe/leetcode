// 979. Distribute Coins in Binary Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; };
class Solution {
public:
    // DFS 返回当前子树需要向外送出（或需要补足）的硬币数
    int dfs(TreeNode* node, int& ans) {
        if (!node) return 0;
        int L = dfs(node->left, ans), R = dfs(node->right, ans);
        ans += (L < 0 ? -L : L) + (R < 0 ? -R : R);
        return node->val + L + R - 1;
    }
    int distributeCoins(TreeNode* root) {
        int ans = 0;
        dfs(root, ans);
        return ans;
    }
};
