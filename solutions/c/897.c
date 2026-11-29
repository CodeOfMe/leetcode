// 897. Increasing Order Search Tree
#include "common.h"

// 递归重构为右链单调递增树，tail 为当前子树重排后应接的尾
struct TreeNode* increasingBST(struct TreeNode* root, struct TreeNode* tail) {
    if (!root) return tail;                             // 空节点返回尾节点
    struct TreeNode* res = increasingBST(root->left, root);   // 先处理左子树
    root->left = NULL;                                  // 清除左指针保证单调
    root->right = increasingBST(root->right, tail);     // 处理右子树并接上 tail
    return res;
}
