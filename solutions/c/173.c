// 173. Binary Search Tree Iterator
#include "common.h"

// 用栈维护中序遍历：栈里始终保存从根到当前节点一路向左的路径
typedef struct {
    struct TreeNode** stk;
    int top, cap;
} BSTIterator;

// 将当前节点及其所有左子节点压栈
static void pushAll(BSTIterator* it, struct TreeNode* node) {
    while (node) {
        if (it->top == it->cap) {
            it->cap *= 2;
            it->stk = (struct TreeNode**)realloc(it->stk, sizeof(struct TreeNode*) * it->cap);
        }
        it->stk[it->top++] = node;
        node = node->left;
    }
}

BSTIterator* bSTIteratorCreate(struct TreeNode* root) {
    BSTIterator* it = (BSTIterator*)malloc(sizeof(BSTIterator));
    it->cap = 16; it->top = 0;
    it->stk = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * it->cap);
    pushAll(it, root);
    return it;
}

// 弹出栈顶即为下一个最小值，再把它的右子树压栈
int bSTIteratorNext(BSTIterator* it) {
    struct TreeNode* cur = it->stk[--it->top];
    pushAll(it, cur->right);
    return cur->val;
}

bool bSTIteratorHasNext(BSTIterator* it) {
    return it->top > 0;
}

void bSTIteratorFree(BSTIterator* it) {
    free(it->stk);
    free(it);
}
