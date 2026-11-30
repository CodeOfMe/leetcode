// 429. N-ary Tree Level Order Traversal
#include "common.h"

struct Node { int val; int numChildren; struct Node** children; };

// 层序遍历（BFS）：q 为当前层节点数组，每层收集所有节点的 val，
// 再把它们的 children（按顺序，跳过空）展开成下一层，直到没有节点。
int** levelOrder(struct Node* root, int* returnSize, int** returnColumnSizes) {
    int** res = NULL;
    int* colSizes = NULL;
    int cnt = 0;

    // 当前层节点数组
    struct Node** q = NULL;
    int qsize = 0;
    if (root) {
        q = (struct Node**)malloc(sizeof(struct Node*));
        q[qsize++] = root;
    }
    while (qsize > 0) {
        // 收集当前层节点值
        int* vals = (int*)malloc(sizeof(int) * qsize);
        for (int i = 0; i < qsize; i++) vals[i] = q[i]->val;
        res = (int**)realloc(res, sizeof(int*) * (cnt + 1));
        colSizes = (int*)realloc(colSizes, sizeof(int) * (cnt + 1));
        res[cnt] = vals;
        colSizes[cnt] = qsize;
        cnt++;
        // 展开下一层（按子节点顺序，跳过空）
        int total = 0;
        for (int i = 0; i < qsize; i++) total += q[i]->numChildren;
        struct Node** nq = (struct Node**)malloc(sizeof(struct Node*) * (total > 0 ? total : 1));
        int nsize = 0;
        for (int i = 0; i < qsize; i++) {
            for (int c = 0; c < q[i]->numChildren; c++) {
                if (q[i]->children[c]) nq[nsize++] = q[i]->children[c];
            }
        }
        free(q);
        q = nq;
        qsize = nsize;
    }
    *returnSize = cnt;
    *returnColumnSizes = colSizes;
    return res;
}
