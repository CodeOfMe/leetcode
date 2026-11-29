// 111. Minimum Depth of Binary Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; };
class Solution {
public:
    // 递归计算节点子树的最小深度
    int compute(TreeNode* node) {
        if (!node) return 0;                       // 空节点深度为 0
        int left_d = compute(node->left);
        int right_d = compute(node->right);
        if (node->left && node->right)
            // 左右孩子都不为空时，取较浅的那一个子树深度加 1
            return min(left_d, right_d) + 1;
        // 只有一个子节点或没有子节点时，返回非空子树深度加 1
        return max(left_d, right_d) + 1;
    }

    // 计算二叉树的最小深度
    int minDepth(TreeNode* root) {
        return compute(root);
    }
};
