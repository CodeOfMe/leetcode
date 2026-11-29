// 919. Complete Binary Tree Inserter
#include "common.h"

typedef struct {
    struct TreeNode** arr;  // 层序数组，下标 i 的孩子在 2i+1 / 2i+2
    int len, cap;
} CBTInserter;

// 广度优先收集已有节点，构建自底向上的完全二叉树表示
CBTInserter* cBTInserterCreate(struct TreeNode* root) {
    CBTInserter* c = (CBTInserter*)malloc(sizeof(CBTInserter));
    c->cap = 64; c->len = 0;
    c->arr = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * c->cap);
    struct TreeNode** q = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * 10000);
    int head = 0, tail = 0;
    q[tail++] = root;
    while (head < tail) {
        struct TreeNode* node = q[head++];
        if (c->len == c->cap) { c->cap *= 2; c->arr = (struct TreeNode**)realloc(c->arr, sizeof(struct TreeNode*) * c->cap); }
        c->arr[c->len++] = node;
        if (node->left) q[tail++] = node->left;
        if (node->right) q[tail++] = node->right;
    }
    free(q);
    return c;
}

// 插入节点，返回插入节点的父节点值
int cBTInserterInsert(CBTInserter* obj, int val) {
    struct TreeNode* parent = obj->arr[(obj->len - 1) / 2];
    struct TreeNode* child = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    child->val = val; child->left = NULL; child->right = NULL;
    if ((obj->len % 2) == 0) parent->right = child;   // len 为偶数填右孩子
    else parent->left = child;                        // 否则填左孩子
    if (obj->len == obj->cap) { obj->cap *= 2; obj->arr = (struct TreeNode**)realloc(obj->arr, sizeof(struct TreeNode*) * obj->cap); }
    obj->arr[obj->len++] = child;
    return parent->val;
}

struct TreeNode* cBTInserterGetRoot(CBTInserter* obj) { return obj->arr[0]; }

void cBTInserterFree(CBTInserter* obj) {
    for (int i = 0; i < obj->len; i++) free(obj->arr[i]);
    free(obj->arr); free(obj);
}
