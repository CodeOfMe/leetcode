// 1123. Lowest Common Ancestor of Deepest Leaves
#include "common.h"

// 返回子树深度；通过指针带回该深度下的最深叶子最近公共祖先
static int helper(struct TreeNode* root, struct TreeNode** outLca) {
    if (!root) { *outLca = NULL; return 0; }

    struct TreeNode* lca1; struct TreeNode* lca2;
    int d1 = helper(root->left, &lca1);
    int d2 = helper(root->right, &lca2);

    struct TreeNode* node;
    if (d1 > d2) node = lca1;
    else if (d1 < d2) node = lca2;
    else node = root;          // 左右等深，当前节点即 LCA

    *outLca = node;
    return (d1 > d2 ? d1 : d2) + 1;
}

struct TreeNode* lcaDeepestLeaves(struct TreeNode* root) {
    struct TreeNode* lca;
    helper(root, &lca);
    return lca;
}
