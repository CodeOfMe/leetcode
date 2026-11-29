// 98. Validate Binary Search Tree
#include "common.h"
struct TreeNode { int val; TreeNode* left; TreeNode* right; TreeNode():val(0),left(nullptr),right(nullptr){} TreeNode(int x):val(x),left(nullptr),right(nullptr){} };
class Solution {
    // 验证节点值是否落在 [mn, mx] 闭区间内，并递归验证左右子树
    bool validate(TreeNode* node, long mn, long mx) {
        if (!node) return true;
        if (node->val < mn || node->val > mx) return false;
        return validate(node->left, mn, (long)node->val - 1)
            && validate(node->right, (long)node->val + 1, mx);
    }
public:
    // 检查二叉树是否为有效二叉搜索树（用 long 边界模拟 ±inf）
    bool isValidBST(TreeNode* root) {
        return validate(root, -4294967296L, 4294967296L);
    }
};
