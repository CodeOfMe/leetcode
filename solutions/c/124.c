// 124. Binary Tree Maximum Path Sum
#include "common.h"

// 用 res 记录全局最大路径和，dfs 返回以当前节点为端点向下的最大单边路径和
static void dfs(struct TreeNode* node, int* res, int* out) {
    if (!node) { *out = INT_MIN; return; }
    int l, r;
    dfs(node->left, res, &l);
    dfs(node->right, res, &r);
    // 以当前节点为根（可含双边）的最大路径和
    int mx = node->val;
    if (l != INT_MIN && l + node->val > mx) mx = l + node->val;
    if (r != INT_MIN && r + node->val > mx) mx = r + node->val;
    int cand = mx;
    int both = node->val;
    if (l != INT_MIN) both += l;
    if (r != INT_MIN) both += r;
    if (both > cand) cand = both;
    if (cand > *res) *res = cand;
    *out = mx;
}

int maxPathSum(struct TreeNode* root) {
    int res = INT_MIN;
    int tmp;
    dfs(root, &res, &tmp);
    return res;
}
