// 1038. Binary Search Tree to Greater Sum Tree
#include "common.h"

// 反的中序遍历（先右、再当前、再左），用一个累加和原地把每个节点替换成
// 所有大于等于它的节点值之和。累加和通过指针传递，避免用全局变量。
static void helper(struct TreeNode* root, int* sum) {
    if (!root) return;
    // 右子树值更大，先处理
    if (root->right) helper(root->right, sum);
    // 当前节点更新为累加值
    *sum += root->val;
    root->val = *sum;
    // 左子树值更小或相等，最后处理
    if (root->left) helper(root->left, sum);
}

struct TreeNode* bstToGst(struct TreeNode* root) {
    int sum = 0;
    helper(root, &sum);
    return root;
}
