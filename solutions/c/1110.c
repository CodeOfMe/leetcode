// 1110. Delete Nodes And Return Forest
#include "common.h"

static int blacklist[1001];   // to_delete 标记表，值 <= 1000

static void dfs(struct TreeNode* node, struct TreeNode* parent,
                struct TreeNode** res, int* cnt) {
    if (!node) return;
    dfs(node->left, node, res, cnt);
    dfs(node->right, node, res, cnt);

    if (blacklist[node->val]) {
        // 从父节点上摘下当前节点
        if (parent && parent->left == node) parent->left = NULL;
        else if (parent) parent->right = NULL;
        // 子树成为新的根
        if (node->left) res[(*cnt)++] = node->left;
        if (node->right) res[(*cnt)++] = node->right;
    }
}

struct TreeNode** delNodes(struct TreeNode* root, int* to_delete, int to_deleteSize, int* returnSize) {
    memset(blacklist, 0, sizeof(blacklist));
    for (int i = 0; i < to_deleteSize; i++) blacklist[to_delete[i]] = 1;

    struct TreeNode** res = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * 1001);
    int cnt = 0;
    dfs(root, NULL, res, &cnt);
    if (root && !blacklist[root->val]) res[cnt++] = root;
    *returnSize = cnt;
    return res;
}
