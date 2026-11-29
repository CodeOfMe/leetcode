// 872. Leaf-Similar Trees
#include "common.h"

// DFS 收集叶子节点值（按从左到右顺序）
static void dfs(struct TreeNode* node, int* arr, int* len) {
    if (node) {
        if (!node->left && !node->right) arr[(*len)++] = node->val; // 叶子节点
        dfs(node->left, arr, len);
        dfs(node->right, arr, len);
    }
}

// 判断两棵树的叶子序列是否相同
bool leafSimilar(struct TreeNode* root1, struct TreeNode* root2) {
    int a1[1024], a2[1024], l1 = 0, l2 = 0;
    dfs(root1, a1, &l1);
    dfs(root2, a2, &l2);
    if (l1 != l2) return false;
    for (int i = 0; i < l1; i++) if (a1[i] != a2[i]) return false;
    return true;
}
