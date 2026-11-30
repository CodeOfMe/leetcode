// 404. Sum of Left Leaves
#include "common.h"

// 递归遍历，累加所有左叶子节点的值
static void left(struct TreeNode* node, int* sm) {
    if (!node) return;
    // 递归处理左子树
    left(node->left, sm);
    // 检查当前节点的左子节点是否为叶节点
    if (node->left && !node->left->left && !node->left->right) {
        *sm += node->left->val;
    }
    // 递归处理右子树
    left(node->right, sm);
}

int sumOfLeftLeaves(struct TreeNode* root) {
    int sm = 0;
    left(root, &sm);
    return sm;
}
