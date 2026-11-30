// 998. Maximum Binary Tree II
#include "common.h"

// 沿右子树下降：若新值更大或到达空位，则把原节点作为新节点左孩子挂上，
// 通过 parent 修正父节点的左右指针（我们只沿 right 下降，故替换 right 即可）。
static struct TreeNode* helper(struct TreeNode* root, int val, struct TreeNode* parent) {
    if (!root || val > root->val) {
        struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
        node->val = val; node->left = root; node->right = NULL;
        if (parent) {
            if (parent->right == root) parent->right = node;
            else parent->left = node;
        }
        return node;
    } else {
        root->right = helper(root->right, val, root);
    }
    return root;
}

struct TreeNode* insertIntoMaxTree(struct TreeNode* root, int val) {
    return helper(root, val, NULL);
}
