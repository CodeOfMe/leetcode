// 687. Longest Univalue Path
#include "common.h"

static int longestVal;

// 返回从 node 出发向下且与 node 值相等的最长单边长度
static int traverse(struct TreeNode* node) {
    if (!node) return 0;
    int left_len = traverse(node->left);
    int right_len = traverse(node->right);
    int left = (node->left && node->left->val == node->val) ? left_len + 1 : 0;
    int right = (node->right && node->right->val == node->val) ? right_len + 1 : 0;
    if (left + right > longestVal) longestVal = left + right;
    return left > right ? left : right;
}

int longestUnivaluePath(struct TreeNode* root) {
    longestVal = 0;
    traverse(root);
    return longestVal;
}
