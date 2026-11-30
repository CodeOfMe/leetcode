// 671. Second Minimum Node In a Binary Tree
#include "common.h"

static int g_root_val;
static int g_sec;

// 深度优先搜索，更新严格大于根值的第二小值
static void dfs(struct TreeNode *node) {
    if (!node) return;
    dfs(node->left);
    dfs(node->right);
    if (g_root_val < node->val && node->val < g_sec) {
        g_sec = node->val;
    }
}

int findSecondMinimumValue(struct TreeNode *root) {
    if (!root) return -1;
    g_root_val = root->val;
    g_sec = INT_MAX;
    dfs(root);
    return g_sec < INT_MAX ? g_sec : -1;
}
