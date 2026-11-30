// 998. Maximum Binary Tree II
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int v) : val(v), left(nullptr), right(nullptr) {} };
class Solution {
public:
    // 沿右子树下降：若新值更大或到达空位，把原节点作为新节点左孩子挂上，
    // 通过 parent 修正父节点指针。
    TreeNode* helper(TreeNode* root, int val, TreeNode* parent) {
        if (!root || val > root->val) {
            TreeNode* node = new TreeNode(val);
            node->left = root;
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
    TreeNode* insertIntoMaxTree(TreeNode* root, int val) {
        return helper(root, val, nullptr);
    }
};
