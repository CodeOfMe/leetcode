// 979. Distribute Coins in Binary Tree
#include "common.h"

struct TreeNode { int val; TreeNode *left; TreeNode *right; };

class Solution {
public:
    // dfs 返回当前子树的硬币盈余（或亏缺），沿途累加 |左| + |右| 即为移动次数
    int dfs(TreeNode* node, int& ans) {
        if (!node) return 0;
        int L = dfs(node->left, ans), R = dfs(node->right, ans);
        ans += abs(L) + abs(R);
        return node->val + L + R - 1;
    }

    int distributeCoins(TreeNode* root) {
        int ans = 0;
        dfs(root, ans);
        return ans;
    }
};
