// 783. Minimum Distance Between BST Nodes
#include "common.h"
#include <tuple>

struct TreeNode { int val; TreeNode* left; TreeNode* right; };

class Solution {
public:
    // 深度优先搜索：空节点返回 (inf, inf, -inf) 表示不存在差值与边界
    // 返回三元组：子树内最小差值、子树最小值、子树最大值
    tuple<double, double, double> dfs(TreeNode* node) {
        if (!node) return {INFINITY, INFINITY, -INFINITY};

        auto [l, lMn, lMx] = dfs(node->left);
        auto [r, rMn, rMx] = dfs(node->right);

        // 当前节点与左子树最大值的差、与右子树最小值的差，连同左右子树内部最小差
        double best = min({l, (double)node->val - lMx, r, rMn - (double)node->val});
        double mn = min(lMn, (double)node->val);
        double mx = max(rMx, (double)node->val);
        return {best, mn, mx};
    }

    // 二叉查找树中任意两节点间的最小差值
    double minDiffInBST(TreeNode* root) {
        return get<0>(dfs(root));
    }
};
