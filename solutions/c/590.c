// 590. N-ary Tree Postorder Traversal
#include "common.h"

struct Node { int val; int numChildren; struct Node** children; };

// 用栈做后序遍历：根->逆序子节点入栈，最后整体反转得到后序
int* postorder(struct Node* root, int* returnSize) {
    *returnSize = 0;
    if (!root) return NULL;
    int cap = 16;
    int* ret = (int*)malloc(sizeof(int) * cap);
    int retsz = 0;

    int scap = 16, ssz = 0;
    struct Node** stack = (struct Node**)malloc(sizeof(struct Node*) * scap);
    stack[ssz++] = root;

    while (ssz > 0) {
        struct Node* node = stack[--ssz];
        if (retsz == cap) { cap *= 2; ret = (int*)realloc(ret, sizeof(int) * cap); }
        ret[retsz++] = node->val;
        // 正序压栈，弹出时即为逆序
        for (int c = 0; c < node->numChildren; c++) {
            if (ssz + 1 > scap) { scap *= 2; stack = (struct Node**)realloc(stack, sizeof(struct Node*) * scap); }
            stack[ssz++] = node->children[c];
        }
    }
    // 整体反转得到后序
    for (int i = 0; i < retsz / 2; i++) {
        int tmp = ret[i]; ret[i] = ret[retsz - 1 - i]; ret[retsz - 1 - i] = tmp;
    }
    free(stack);
    *returnSize = retsz;
    return ret;
}
