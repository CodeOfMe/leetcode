// 199. Binary Tree Right Side View
#include "common.h"

// 右视图：逐层 BFS，每层取最后一个非空节点的值
int* rightSideView(struct TreeNode* root, int* returnSize) {
    // q 初始 [root]，动态数组，逐层构建下一层非空子节点
    int qCap = 4, qN = 0;
    struct TreeNode** q = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * qCap);
    q[qN++] = root;

    int resCap = 4, resN = 0;
    int* res = (int*)malloc(sizeof(int) * resCap);

    for (;;) {
        // any(q)：q 中是否有非空节点
        int anyNonNull = 0;
        for (int i = 0; i < qN; i++) if (q[i]) { anyNonNull = 1; break; }
        if (!anyNonNull) break;

        // 当前层最右节点（最后一个元素一定非空，因为下一层只放非空节点）
        struct TreeNode* last = q[qN - 1];
        if (resN == resCap) { resCap *= 2; res = (int*)realloc(res, sizeof(int) * resCap); }
        res[resN++] = last->val;

        // 生成下一层（仅非空子节点）
        int nqCap = 4, nqN = 0;
        struct TreeNode** nq = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * nqCap);
        for (int i = 0; i < qN; i++) {
            struct TreeNode* node = q[i];
            if (!node) continue;
            if (node->left) {
                if (nqN == nqCap) { nqCap *= 2; nq = (struct TreeNode**)realloc(nq, sizeof(struct TreeNode*) * nqCap); }
                nq[nqN++] = node->left;
            }
            if (node->right) {
                if (nqN == nqCap) { nqCap *= 2; nq = (struct TreeNode**)realloc(nq, sizeof(struct TreeNode*) * nqCap); }
                nq[nqN++] = node->right;
            }
        }
        free(q);
        q = nq; qN = nqN;
    }
    free(q);
    *returnSize = resN;
    return res;
}
