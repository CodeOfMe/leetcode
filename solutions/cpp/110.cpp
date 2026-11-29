// 110. Balanced Binary Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
    // 计算节点高度，返回 -1 表示子树不平衡
    int computeHeight(TreeNode* node) {
        if (!node) return 0;                 // 空节点高度为 0
        int left_h = computeHeight(node->left);
        int right_h = computeHeight(node->right);
        // 任一子树不平衡或左右高度差大于 1，返回 -1
        if (left_h == -1 || right_h == -1 || abs(left_h - right_h) > 1) return -1;
        return max(left_h, right_h) + 1;
    }
public:
    // 高度结果不为 -1 即平衡
    bool isBalanced(TreeNode* root) {
        return computeHeight(root) != -1;
    }
};
