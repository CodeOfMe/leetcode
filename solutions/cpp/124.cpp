// 124. Binary Tree Maximum Path Sum
#include "common.h"

struct TreeNode { int val; TreeNode *left; TreeNode *right; };

class Solution {
public:
    // res 记录全局最大路径和；dfs 返回以当前节点为端点向下的最大单边路径和
    int dfs(TreeNode* node, int& res) {
        if (!node) return INT_MIN;
        int l = dfs(node->left, res), r = dfs(node->right, res);
        // 以当前节点为端点的最大单边路径和
        int mx = node->val;
        if (l != INT_MIN) mx = max(mx, l + node->val);
        if (r != INT_MIN) mx = max(mx, r + node->val);
        // 更新全局最大路径和（可含双边）
        int cand = mx;
        int both = node->val;
        if (l != INT_MIN) both += l;
        if (r != INT_MIN) both += r;
        cand = max(cand, both);
        res = max(res, cand);
        return mx;
    }

    int maxPathSum(TreeNode* root) {
        int res = INT_MIN;
        dfs(root, res);
        return res;
    }
};
