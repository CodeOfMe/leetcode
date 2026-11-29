// 1028. Recover a Tree From Preorder Traversal
#include "common.h"

// 解析前序字符串：每个节点前导 '-' 的个数即其深度。用 stack[d] 记录深度 d 的节点，
// 新节点挂到 stack[d-1] 的 left（空）或 right（非空）。与原 Python 的递归构造等价。
struct TreeNode* recoverFromPreorder(char* S) {
    int n = (int)strlen(S);
    // 节点数不超过 n，深度不超过 n
    struct TreeNode** stack = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * (n + 1));
    for (int i = 0; i <= n; i++) stack[i] = NULL;

    struct TreeNode* root = NULL;
    int i = 0;
    while (i < n) {
        int depth = 0;
        while (i < n && S[i] == '-') { depth++; i++; }
        int val = 0;
        while (i < n && S[i] >= '0' && S[i] <= '9') { val = val * 10 + (S[i] - '0'); i++; }

        struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
        node->val = val; node->left = NULL; node->right = NULL;

        if (depth == 0) {
            root = node;
        } else {
            struct TreeNode* parent = stack[depth - 1];
            if (parent->left == NULL) parent->left = node;
            else parent->right = node;
        }
        stack[depth] = node;
    }
    free(stack);
    return root;
}
