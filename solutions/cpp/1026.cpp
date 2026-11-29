// 1026. Maximum Difference Between Node and Ancestor
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; };

class Solution {
    int res = 0;

    // 返回以 node 为根子树的 (最小值, 最大值)，沿途用祖先差更新 res
    pair<int, int> dfs(TreeNode* node) {
        int mx = node->val, mn = node->val;

        if (node->left) {
            auto [lMn, lMx] = dfs(node->left);
            mx = max(mx, lMx);
            mn = min(mn, lMn);
            res = max({res, abs(lMn - node->val), abs(lMx - node->val)});
        }

        if (node->right) {
            auto [rMn, rMx] = dfs(node->right);
            mx = max(mx, rMx);
            mn = min(mn, rMn);
            res = max({res, abs(rMn - node->val), abs(rMx - node->val)});
        }

        return {mn, mx};
    }

public:
    // 计算二叉树中任意两个节点值之间的最大差值，其中较大节点是较小节点的祖先
    int maxAncestorDiff(TreeNode* root) {
        res = 0;
        dfs(root);
        return res;
    }
};
