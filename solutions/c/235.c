// 235. Lowest Common Ancestor of a BST
#include "common.h"

// 利用 BST 有序性：两者都小走左，两者都大走右，否则当前节点即分叉点
struct TreeNode* lowestCommonAncestor(struct TreeNode* root, struct TreeNode* p, struct TreeNode* q) {
    if (p->val < root->val && q->val < root->val)
        return lowestCommonAncestor(root->left, p, q);
    if (p->val > root->val && q->val > root->val)
        return lowestCommonAncestor(root->right, p, q);
    return root;
}
