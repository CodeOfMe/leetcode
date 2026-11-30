// 230. Kth Smallest Element in a BST
#include "common.h"

// 中序遍历（左-根-右），用一个计数器计数，计到第 k 个时记录结果
static void dfs(struct TreeNode* root, int* k, int* cnt, int* res) {
    if (!root) return;
    if (*cnt < *k && root->left) dfs(root->left, k, cnt, res);
    (*cnt)++;
    if (*cnt == *k) *res = root->val;
    if (*cnt < *k && root->right) dfs(root->right, k, cnt, res);
}

int kthSmallest(struct TreeNode* root, int k) {
    int cnt = 0, res = 0;
    dfs(root, &k, &cnt, &res);
    return res;
}
