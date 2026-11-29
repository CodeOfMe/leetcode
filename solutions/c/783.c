// 783. Minimum Distance Between BST Nodes
#include "common.h"

// 返回三元组：子树内最小差值、子树最小值、子树最大值
typedef struct { double best; double mn; double mx; } Res;

// 深度优先搜索：空节点返回 (inf, inf, -inf) 表示不存在差值与边界
static Res dfs(struct TreeNode* node) {
    if (!node) {
        Res r = { INFINITY, INFINITY, -INFINITY };
        return r;
    }
    Res l = dfs(node->left);
    Res r = dfs(node->right);

    // 当前节点与左子树最大值的差、与右子树最小值的差，连同左右子树内部最小差
    double best = l.best;
    if (node->val - l.mx < best) best = node->val - l.mx;
    if (r.best < best) best = r.best;
    if (r.mn - node->val < best) best = r.mn - node->val;

    double mn = (l.mn < node->val) ? l.mn : node->val;
    double mx = (r.mx > node->val) ? r.mx : node->val;

    Res out = { best, mn, mx };
    return out;
}

// 二叉查找树中任意两节点间的最小差值
double minDiffInBST(struct TreeNode* root) {
    return dfs(root).best;
}
