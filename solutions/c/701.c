// 701. Insert into a Binary Search Tree
#include "common.h"

// 在二叉搜索树中插入 val：递归下探到空位再创建新节点，原树就地修改并返回根
struct TreeNode* insertIntoBST(struct TreeNode* root, int val) {
    if (root == NULL) {
        struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
        node->val = val;
        node->left = node->right = NULL;
        return node;
    }
    if (root->val > val)
        root->left = insertIntoBST(root->left, val);
    else if (root->val < val)
        root->right = insertIntoBST(root->right, val);
    return root;
}
