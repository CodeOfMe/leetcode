// 700. Search in a Binary Search Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; };

class Solution {
public:
    // 二叉搜索树查找：目标小往左，大往右，否则返回当前节点
    TreeNode* searchBST(TreeNode* root, int val) {
        if (root && val < root->val)
            return searchBST(root->left, val);
        else if (root && val > root->val)
            return searchBST(root->right, val);
        return root;
    }
};
