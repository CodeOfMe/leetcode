// 938. Range Sum of BST
#include "common.h"

int rangeSumBST(struct TreeNode* root, int low, int high) {
    // 中序递归：命中范围就累加节点值，否则只向可能越界的子树继续
    if (root == NULL) return 0;
    int left = rangeSumBST(root->left, low, high);
    int right = rangeSumBST(root->right, low, high);
    if (root->val < low) return left + right;
    if (root->val > high) return left + right;
    return left + right + root->val;
}
