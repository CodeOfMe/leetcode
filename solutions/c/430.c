// 430. Flatten a Multilevel Doubly Linked List
#include "common.h"

// 多维双向链表节点：在普通双向链表基础上多一个 child 指针
struct N430 {
    int val;
    struct N430 *prev, *next, *child;
};

// 用一个节点指针栈，DFS 下钻 child 分支，忠实还原 Python 的迭代栈写法
struct N430* flatten(struct N430* head) {
    struct N430 *root = head, *cur = head;
    struct N430 *stack[1024];
    int top = 0;
    while (top > 0 || cur) {
        if (cur->child) {
            if (cur->next) stack[top++] = cur->next;
            struct N430 *newn = cur->child;
            newn->prev = cur;
            cur->child = NULL;
            cur->next = newn;
            cur = newn;
        } else if (!cur->next && top > 0) {
            cur->next = stack[--top];
            cur->next->prev = cur;
            cur = cur->next;
        } else {
            cur = cur->next;
        }
    }
    return root;
}
