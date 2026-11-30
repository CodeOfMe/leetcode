// 965. 单值二叉树 (Univalued Binary Tree)
#include "common.h"

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
public:
    // 检查是否为单值二叉树
    bool isUnivalTree(TreeNode* root) {
        // 如果根节点为空，返回 true
        if (!root) return true;
        // 检查左子节点值是否等于根节点值
        if (root->left && root->left->val != root->val) return false;
        // 检查右子节点值是否等于根节点值
        if (root->right && root->right->val != root->val) return false;
        // 递归检查左、右子树
        return isUnivalTree(root->left) && isUnivalTree(root->right);
    }
};
