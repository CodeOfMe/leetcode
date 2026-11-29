// 1145. Binary Tree Coloring Game
#include "common.h"

// 递归统计每个子树节点数；找到值为 x 的节点，记录其左右子树节点数 c[0],c[1]。
static int g_c[2];
static int g_x;

static int count(struct TreeNode* node) {
    if (!node) return 0;
    int l = count(node->left), r = count(node->right);
    if (node->val == g_x) { g_c[0] = l; g_c[1] = r; }
    return l + r + 1;
}

bool btreeGameWinningMove(struct TreeNode* root, int n, int x) {
    g_x = x; g_c[0] = 0; g_c[1] = 0;
    int total_nodes = count(root);
    // 剩余部分（非 x 所在子树）= total - c[0] - c[1] - 1
    int rest = total_nodes - g_c[0] - g_c[1] - 1;
    int maxsub = g_c[0] > g_c[1] ? g_c[0] : g_c[1];
    if (rest > maxsub) maxsub = rest;
    // total//2 < max(max(c), rest)
    return (total_nodes / 2) < maxsub;
}
