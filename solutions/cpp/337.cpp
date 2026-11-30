// 337. House Robber III
#include "common.h"
struct TreeNode { int val; TreeNode* left; TreeNode* right; TreeNode():val(0),left(nullptr),right(nullptr){} };

class Solution {
public:
    // 给定一棵二叉树，实现打家劫舍：不能同时偷两个相邻节点。
    // dfs 返回 pair：{不偷当前节点的最大值, 偷当前节点的收益}
    pair<int, int> dfs(TreeNode* node) {
        if (!node) return {0, 0};                       // 空节点返回两个 0
        auto l = dfs(node->left);                        // 递归处理左子树
        auto r = dfs(node->right);                       // 递归处理右子树

        int no_steal = max(l.first, l.second) + max(r.first, r.second);  // 不偷当前节点
        int steal = node->val + l.first + r.first;       // 偷当前节点

        return {no_steal, steal};
    }

    int rob(TreeNode* root) {
        auto res = dfs(root);
        return max(res.first, res.second);
    }
};
