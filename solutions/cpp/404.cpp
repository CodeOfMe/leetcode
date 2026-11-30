// 404. Sum of Left Leaves
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
public:
    // 递归函数，用于遍历节点并累加左叶子节点值
    void left(TreeNode* node, int& sm) {
        if (!node) return;
        // 递归处理左子树
        left(node->left, sm);
        // 检查当前节点的左子节点是否为叶节点
        if (node->left && !node->left->left && !node->left->right) {
            sm += node->left->val;
        }
        // 递归处理右子树
        left(node->right, sm);
    }

    // 计算二叉树中所有左叶子节点的和
    int sumOfLeftLeaves(TreeNode* root) {
        int sm = 0;
        left(root, sm);
        return sm;
    }
};
