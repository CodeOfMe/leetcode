// 116. Populating Next Right Pointers in Each Node
#include "common.h"

// 本题节点带 next 指针，common.h 未定义，自行给出最小定义
struct Node { int val; struct Node *left; struct Node *right; struct Node *next; };

// 队列层序遍历，记录上一节点及其层级；同层则把 prev->next 指向当前
struct Node* connect(struct Node* root) {
    if (!root) return root;
    // 简单数组队列（节点数上界内）
    int cap = 6000;
    struct Node** q = (struct Node**)malloc(sizeof(struct Node*) * cap);
    int* qpos = (int*)malloc(sizeof(int) * cap);
    int front = 0, back = 0;
    q[back] = root; qpos[back] = 1; back++;
    struct Node* prev = NULL; int prevPos = 0;
    while (front < back) {
        struct Node* curr = q[front]; int pos = qpos[front]; front++;
        // 非首个且与上一节点同层，则连接
        if (prev && prevPos == pos) prev->next = curr;
        prev = curr; prevPos = pos;
        if (curr->left) { q[back] = curr->left; qpos[back] = pos + 1; back++; }
        if (curr->right) { q[back] = curr->right; qpos[back] = pos + 1; back++; }
    }
    free(q); free(qpos);
    return root;
}
