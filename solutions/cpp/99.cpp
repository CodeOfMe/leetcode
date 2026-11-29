// 99. Recover Binary Search Tree
#include "common.h"
struct TreeNode { int val; TreeNode* left; TreeNode* right; TreeNode():val(0),left(nullptr),right(nullptr){} TreeNode(int x):val(x),left(nullptr),right(nullptr){} };
class Solution {
    TreeNode *swap1 = nullptr, *swap2 = nullptr, *smaller = nullptr;

    // 中序遍历，找到被交换的两个节点
    void inorder(TreeNode* node) {
        if (!node) return;
        inorder(node->left);

        // 中序序列里出现逆序对：前一个节点值大于当前节点值
        if (smaller && smaller->val > node->val) {
            if (!swap1) swap1 = smaller; // 第一个错误节点取首个逆序对前者
            swap2 = node;                // 第二个错误节点取最后逆序对后者
        }
        smaller = node;

        inorder(node->right);
    }
public:
    // 修复 BST 中被交换的两个节点（原地交换值恢复正确排序）
    void recoverTree(TreeNode* root) {
        inorder(root);
        if (swap1) swap(swap1->val, swap2->val);
    }
};
