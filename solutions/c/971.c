// 971. Flip Binary Tree To Match Preorder Traversal
#include "common.h"

// 按前序匹配 voyage：节点值对不上则失败。
// 若左孩子存在且其值不等于 voyage 下一项，则交换左右孩子并记录该节点值。
static bool dfs(struct TreeNode* node, int* voyage, int voyageSize, int* idx, int* res, int* rn) {
    if (!node) return true;
    if (*idx >= voyageSize || node->val != voyage[*idx]) return false;
    (*idx)++;
    if (node->left && (*idx >= voyageSize || node->left->val != voyage[*idx])) {
        struct TreeNode* t = node->left;
        node->left = node->right;
        node->right = t;
        res[(*rn)++] = node->val;
    }
    return dfs(node->left, voyage, voyageSize, idx, res, rn) &&
           dfs(node->right, voyage, voyageSize, idx, res, rn);
}

int* flipMatchVoyage(struct TreeNode* root, int* voyage, int voyageSize, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * (voyageSize + 1));
    int rn = 0, idx = 0;
    if (dfs(root, voyage, voyageSize, &idx, res, &rn)) {
        *returnSize = rn;
    } else {
        res[0] = -1;
        *returnSize = 1;
    }
    return res;
}
