// 538. Convert BST to Greater Tree
#include "common.h"

// 忠实移植 Python：反序中序遍历（右->根->左），累加和 residue 更新节点值。
static int g_residue;

static void traverse(struct TreeNode* node) {
    if (!node) return;
    traverse(node->right);
    node->val += g_residue;     // residue[0] = node.val + residue[0]
    g_residue = node->val;
    traverse(node->left);
}

struct TreeNode* convertBST(struct TreeNode* root) {
    g_residue = 0;
    traverse(root);
    return root;
}
