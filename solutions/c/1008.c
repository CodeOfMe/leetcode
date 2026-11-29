// 1008. Construct Binary Search Tree from Preorder Traversal
#include "common.h"

// 用栈维护当前父节点链，忠实还原先序构建 BST 的 O(n) 解法
struct TreeNode* bstFromPreorder(int* preorder, int preorderSize) {
    if (preorderSize <= 0) return NULL;
    struct TreeNode* root = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    root->val = preorder[0]; root->left = NULL; root->right = NULL;
    // 栈保存节点指针
    struct TreeNode** stack = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * preorderSize);
    int top = 0;
    stack[top++] = root;
    for (int i = 1; i < preorderSize; i++) {
        int value = preorder[i];
        struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
        node->val = value; node->left = NULL; node->right = NULL;
        if (value < stack[top - 1]->val) {
            // 小于栈顶则为左子
            stack[top - 1]->left = node;
            stack[top++] = node;
        } else {
            // 弹出所有小于当前值的节点
            struct TreeNode* last = NULL;
            while (top > 0 && stack[top - 1]->val < value) {
                last = stack[--top];
            }
            last->right = node;
            stack[top++] = node;
        }
    }
    free(stack);
    return root;
}
