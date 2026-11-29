// 617. Merge Two Binary Trees
#include "common.h"

// 合并两棵二叉树，将它们的节点值相加。
struct TreeNode* mergeTrees(struct TreeNode* t1, struct TreeNode* t2) {
    if (t1 && t2) {
        // 创建新的根节点，值为两棵树根节点值之和
        struct TreeNode* root = (struct TreeNode*)malloc(sizeof(struct TreeNode));
        root->val = t1->val + t2->val;
        // 递归合并左子树和右子树
        root->left = mergeTrees(t1->left, t2->left);
        root->right = mergeTrees(t1->right, t2->right);
        return root;
    } else {
        // 至少一棵为空，返回非空的那棵（都为空则返回 NULL）
        return t1 ? t1 : t2;
    }
}
