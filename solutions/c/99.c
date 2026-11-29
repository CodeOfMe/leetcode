// 99. Recover Binary Search Tree
#include "common.h"

// 中序遍历，找到被交换的两个节点后交换回它们的值
static void inorder(struct TreeNode* node, struct TreeNode** swap1,
                    struct TreeNode** swap2, struct TreeNode** smaller) {
    if (!node) return;
    inorder(node->left, swap1, swap2, smaller);

    // 中序序列里出现逆序对：前一个节点值大于当前节点值
    if (*smaller && (*smaller)->val > node->val) {
        if (!*swap1) *swap1 = *smaller; // 第一个错误节点取首个逆序对的前者
        *swap2 = node;                  // 第二个错误节点取最后一个逆序对的后者
    }
    *smaller = node;

    inorder(node->right, swap1, swap2, smaller);
}

// 修复 BST 中被交换的两个节点（原地交换值恢复正确排序）
void recoverTree(struct TreeNode* root) {
    struct TreeNode *swap1 = NULL, *swap2 = NULL, *smaller = NULL;
    inorder(root, &swap1, &swap2, &smaller);
    if (swap1) {
        int tmp = swap1->val;
        swap1->val = swap2->val;
        swap2->val = tmp;
    }
}
