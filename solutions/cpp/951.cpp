// 951. Flip Equivalent Binary Trees
#include "common.h"
struct TreeNode { int val; TreeNode* left; TreeNode* right; TreeNode(int x):val(x),left(nullptr),right(nullptr){} };
class Solution {
public:
    bool flipEquiv(TreeNode* root1, TreeNode* root2) {
        if (!root1 || !root2) return root1 == root2; // 同时为空才等价
        // 左子节点不匹配时翻转 root1 的左右子树
        if ((root1->left && root2->left && root1->left->val != root2->left->val)
            || (!root1->left && root2->left)
            || (root1->left && !root2->left)) {
            swap(root1->left, root1->right);
        }
        return root1->val == root2->val
            && flipEquiv(root1->left, root2->left)
            && flipEquiv(root1->right, root2->right);
    }
};
