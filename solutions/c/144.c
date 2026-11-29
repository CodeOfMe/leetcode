// 144. Binary Tree Preorder Traversal
#include "common.h"

// 忠实移植 Python 的队列法：res 始终维护成先序顺序，q 为当前层待展开节点。
// 对每个 node，把右孩子插到 res 中 node 之后，再把左孩子插到 node 之后，
// 于是 res 变成 node, left, right 的先序排列；tmp 收集下一层节点。

// 在动态数组里查找 node 的下标，找不到返回 -1
static int indexOf(struct TreeNode** a, int n, struct TreeNode* node) {
    for (int i = 0; i < n; i++) if (a[i] == node) return i;
    return -1;
}

// 在数组 a（长度 *len，容量 cap）的 pos 处插入 node
static void insertAt(struct TreeNode*** a, int* len, int* cap, int pos, struct TreeNode* node) {
    if (*len == *cap) { *cap = *cap ? *cap * 2 : 4; *a = (struct TreeNode**)realloc(*a, sizeof(struct TreeNode*) * *cap); }
    for (int i = *len; i > pos; i--) (*a)[i] = (*a)[i - 1];
    (*a)[pos] = node;
    (*len)++;
}

int* preorderTraversal(struct TreeNode* root, int* returnSize) {
    // res 初始 [root]，q 初始 [root]
    int resCap = 4, resN = 0;
    struct TreeNode** res = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * resCap);
    res[resN++] = root;

    int qCap = 4, qN = 1;
    struct TreeNode** q = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * qCap);
    q[0] = root;

    // any(q)：q 中是否有非空节点
    int anyNonNull = (root != NULL);
    while (anyNonNull) {
        int tmpCap = 4, tmpN = 0;
        struct TreeNode** tmp = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * tmpCap);
        anyNonNull = 0;
        for (int k = 0; k < qN; k++) {
            struct TreeNode* node = q[k];
            if (!node) continue;
            if (node->right) {
                insertAt(&res, &resN, &resCap, indexOf(res, resN, node) + 1, node->right);
                insertAt(&tmp, &tmpN, &tmpCap, tmpN, node->right);   // tmp.append
                anyNonNull = 1;
            }
            if (node->left) {
                insertAt(&res, &resN, &resCap, indexOf(res, resN, node) + 1, node->left);
                // tmp.insert(-1, left)：插到最后一个元素之前；空则等价于追加
                int pos = tmpN > 0 ? tmpN - 1 : tmpN;
                insertAt(&tmp, &tmpN, &tmpCap, pos, node->left);
                anyNonNull = 1;
            }
        }
        free(q);
        q = tmp; qN = tmpN;
    }

    // 过滤掉 None，返回节点值
    int* out = (int*)malloc(sizeof(int) * (resN > 0 ? resN : 1));
    int m = 0;
    for (int i = 0; i < resN; i++) if (res[i]) out[m++] = res[i]->val;
    free(res); free(q);
    *returnSize = m;
    return out;
}
