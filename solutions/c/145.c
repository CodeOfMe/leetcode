// 145. Binary Tree Postorder Traversal
#include "common.h"

// 用栈做"根-右-左"的变体前序遍历，最后整体反转即得后序遍历结果
int* postorderTraversal(struct TreeNode* root, int* returnSize) {
    *returnSize = 0;
    struct TreeNode** st = malloc(sizeof(struct TreeNode*) * 1024);
    int stop = 0, stcap = 1024;
    int* out = malloc(sizeof(int) * 1024);
    int outcap = 1024;
    if (root) st[stop++] = root;
    while (stop > 0) {
        struct TreeNode* node = st[--stop];
        if (*returnSize == outcap) {
            outcap *= 2;
            out = realloc(out, sizeof(int) * outcap);
        }
        out[(*returnSize)++] = node->val;
        // 依次压入右、左子节点，确保先处理左子树
        if (node->right) {
            if (stop == stcap) { stcap *= 2; st = realloc(st, sizeof(struct TreeNode*) * stcap); }
            st[stop++] = node->right;
        }
        if (node->left) {
            if (stop == stcap) { stcap *= 2; st = realloc(st, sizeof(struct TreeNode*) * stcap); }
            st[stop++] = node->left;
        }
    }
    free(st);
    // 反转数组以获得正确的后序遍历结果
    int lo = 0, hi = *returnSize - 1;
    while (lo < hi) {
        int t = out[lo]; out[lo] = out[hi]; out[hi] = t;
        lo++; hi--;
    }
    return out;
}
