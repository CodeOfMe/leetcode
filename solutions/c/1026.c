// 1026. Maximum Difference Between Node and Ancestor
#include "common.h"

// 文件内静态累加答案，避免层层传参
static int g_res;

// 返回以 node 为根子树的最小值与最大值，沿途用祖先差更新答案
static void dfs1026(struct TreeNode* node, int* mn, int* mx) {
    int lo = node->val, hi = node->val;

    if (node->left) {
        int lMn, lMx;
        dfs1026(node->left, &lMn, &lMx);
        if (lMx > hi) hi = lMx;
        if (lMn < lo) lo = lMn;
        int d1 = abs(lMn - node->val), d2 = abs(lMx - node->val);
        if (d1 > g_res) g_res = d1;
        if (d2 > g_res) g_res = d2;
    }

    if (node->right) {
        int rMn, rMx;
        dfs1026(node->right, &rMn, &rMx);
        if (rMx > hi) hi = rMx;
        if (rMn < lo) lo = rMn;
        int d1 = abs(rMn - node->val), d2 = abs(rMx - node->val);
        if (d1 > g_res) g_res = d1;
        if (d2 > g_res) g_res = d2;
    }

    *mn = lo; *mx = hi;
}

int maxAncestorDiff(struct TreeNode* root) {
    g_res = 0;
    int mn, mx;
    dfs1026(root, &mn, &mx);
    return g_res;
}
