// 1038. Binary Search Tree to Greater Sum Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; };

class Solution {
    int val = 0; // 类成员，记录累加值
public:
    // 反的中序遍历，原地把节点改成累加树
    TreeNode* bstToGst(TreeNode* root) {
        if (root->right) bstToGst(root->right);
        root->val = (val = val + root->val);
        if (root->left) bstToGst(root->left);
        return root;
    }
};
