// 114. Flatten Binary Tree to Linked List
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
    // 后序递归：把左子树移到右链，返回调整后该子树最右节点
    TreeNode* traverse(TreeNode* node) {
        if (!node) return nullptr;
        TreeNode* left = traverse(node->left);
        TreeNode* right = traverse(node->right);
        if (node->left) {                    // 左子树移到右子树位置，断开左链
            node->right = node->left;
            node->left = nullptr;
        }
        if (right) return right;
        if (left) return left;
        return node;
    }
public:
    void flatten(TreeNode* root) {
        traverse(root);
    }
};
