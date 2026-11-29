// 530. Minimum Absolute Difference in BST
#include "common.h"

// 忠实移植 Python：dfs 返回子树的 (最小值, 最大值)，空树返回 (+inf, -inf)，
// 用全局 res 记录任意相邻差的最小值。空子树用 INT 极值做哨兵，参与差值时用 long long
// 防止溢出（这些差值很大不会被选为最小值，与 Python 用 maxsize 哨兵的行为一致）。
static long long g_res;

static void dfs(struct TreeNode* node, int* out_min, int* out_max) {
    if (!node) {
        *out_min = INT_MAX;     // sys.maxsize
        *out_max = INT_MIN;     // -sys.maxsize
        return;
    }
    int lMn, lMx, rMn, rMx;
    dfs(node->left, &lMn, &lMx);
    dfs(node->right, &rMn, &rMx);

    // 更新最小差值：与左子树最大值、右子树最小值之差（long long 防溢出）
    long long a = (long long)node->val - lMx;
    long long b = (long long)rMn - node->val;
    if (a < g_res) g_res = a;
    if (b < g_res) g_res = b;

    *out_min = node->val < lMn ? node->val : lMn;
    *out_max = node->val > rMx ? node->val : rMx;
}

int getMinimumDifference(struct TreeNode* root) {
    g_res = INT_MAX;
    int mn, mx;
    dfs(root, &mn, &mx);
    return (int)g_res;
}
