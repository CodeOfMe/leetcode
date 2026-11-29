// 95. Unique Binary Search Trees II
#include "common.h"

// 深度优先，构造值域 [l, r] 上的所有 BST，返回节点指针数组，*cnt 返回数量
struct TreeNode** dfs(int l, int r, int* cnt) {
    if (r < l) { // 边界条件：空子树，用一个 NULL 占位
        struct TreeNode** arr = (struct TreeNode**)malloc(sizeof(struct TreeNode*));
        arr[0] = NULL;
        *cnt = 1;
        return arr;
    }

    int cap = 16, size = 0;
    struct TreeNode** arr = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * cap);

    for (int m = l; m <= r; m++) { // 枚举每个可能的根节点值
        int lcnt, rcnt;
        struct TreeNode** left = dfs(l, m - 1, &lcnt);   // 左子树所有情况
        struct TreeNode** right = dfs(m + 1, r, &rcnt);  // 右子树所有情况

        for (int i = 0; i < lcnt; i++) {
            for (int j = 0; j < rcnt; j++) {
                struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
                node->val = m;
                node->left = left[i];    // 连接左子树
                node->right = right[j];  // 连接右子树

                if (size == cap) { cap *= 2; arr = (struct TreeNode**)realloc(arr, sizeof(struct TreeNode*) * cap); }
                arr[size++] = node;      // 收集所有可能的树
            }
        }
        free(left);
        free(right);
    }

    *cnt = size;
    return arr;
}

// 生成 1..n 的所有结构不同的二叉搜索树
struct TreeNode** generateTrees(int n, int* returnSize) {
    if (n == 0) { *returnSize = 0; return NULL; }
    int cnt;
    struct TreeNode** res = dfs(1, n, &cnt);
    *returnSize = cnt;
    return res;
}
