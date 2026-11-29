// 101. Symmetric Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
    // 检查两棵子树是否互为镜像
    bool isMirror(TreeNode* left, TreeNode* right) {
        if (!left && !right) return true;
        if (!left || !right) return false;
        if (left->val == right->val) {
            return isMirror(left->left, right->right) &&
                   isMirror(left->right, right->left);
        }
        return false;
    }
public:
    bool isSymmetric(TreeNode* root) {
        if (!root) return true;   // 空树是对称的
        return isMirror(root->left, root->right);
    }
};
