// 94. Binary Tree Inorder Traversal
#include "common.h"

// 手写栈完成中序遍历，不依赖递归
struct Stack { struct TreeNode** data; int top, cap; };

void push(struct Stack* s, struct TreeNode* n) { s->data[s->top++] = n; }
struct TreeNode* pop(struct Stack* s) { return s->data[--s->top]; }
int stkempty(struct Stack* s) { return s->top == 0; }

int* inorderTraversal(struct TreeNode* root, int* returnSize) {
    *returnSize = 0;
    struct Stack st = { malloc(sizeof(struct TreeNode*) * 1024), 0, 1024 };
    int* out = malloc(sizeof(int) * 1024);
    int outcap = 1024;
    struct TreeNode* cur = root;
    while (cur || !stkempty(&st)) {
        while (cur) { push(&st, cur); cur = cur->left; }
        cur = pop(&st);
        if (*returnSize == outcap) { outcap *= 2; out = realloc(out, sizeof(int)*outcap); }
        out[(*returnSize)++] = cur->val;
        cur = cur->right;
    }
    free(st.data);
    return out;
}
