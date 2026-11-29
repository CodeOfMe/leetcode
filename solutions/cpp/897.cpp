// 897. Increasing Order Search Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(nullptr), right(nullptr) {} };
class Solution {
public:
    // 递归重构为右链单调递增树，tail 为重排后应接的尾
    TreeNode* increasingBST(TreeNode* root, TreeNode* tail = nullptr) {
        if (!root) return tail;                            // 空节点返回尾节点
        TreeNode* res = increasingBST(root->left, root);   // 先处理左子树
        root->left = nullptr;                              // 清除左指针保证单调
        root->right = increasingBST(root->right, tail);    // 处理右子树并接上 tail
        return res;
    }
};
