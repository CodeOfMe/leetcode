// 589. N-ary Tree Preorder Traversal
#include "common.h"

struct Node { int val; int numChildren; struct Node** children; };

// 用队列做前序遍历：每次取出队首，依次把子节点插到队首
int* preorder(struct Node* root, int* returnSize) {
    *returnSize = 0;
    if (!root) return NULL;
    int cap = 16, sz = 0;
    int* ret = (int*)malloc(sizeof(int) * cap);

    // 用一个数组当双端队列，q 指向队首
    int qcap = 16, head = 0;
    struct Node** q = (struct Node**)malloc(sizeof(struct Node*) * qcap);
    int tail = 0;
    q[tail++] = root;

    while (head < tail) {
        struct Node* node = q[head++];
        if (*returnSize == cap) { cap *= 2; ret = (int*)realloc(ret, sizeof(int) * cap); }
        ret[(*returnSize)++] = node->val;
        // 把 children 逆序放到队首，保证从左到右弹出
        for (int c = node->numChildren - 1; c >= 0; c--) {
            if (tail + 1 > qcap) { qcap *= 2; q = (struct Node**)realloc(q, sizeof(struct Node*) * qcap); }
            q[tail++] = node->children[c];
        }
    }
    (void)sz;
    free(q);
    return ret;
}
