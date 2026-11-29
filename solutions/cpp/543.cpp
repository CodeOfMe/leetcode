// 543. Diameter of Binary Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x):val(x),left(nullptr),right(nullptr){} };
class Solution {
public:
    // 忠实移植 Python：DFS 返回向下的最长路径长度，res 记录左右路径之和的最大值。
    int res;

    int traverse(TreeNode* node) {
        if (!node) return 0;
        int left = traverse(node->left);
        int right = traverse(node->right);
        res = std::max(left + right, res);
        return 1 + std::max(left, right);
    }

    int diameterOfBinaryTree(TreeNode* root) {
        res = 0;
        traverse(root);
        return res;
    }
};
