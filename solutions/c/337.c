// 337. House Robber III
#include "common.h"

// 给定一棵二叉树，实现打家劫舍：不能同时偷两个相邻节点。
// dfs 返回通过出参 (no_steal, steal)：不偷当前节点的最大值、偷当前节点的收益
static void dfs(struct TreeNode* node, int* no_steal, int* steal) {
    if (!node) { *no_steal = 0; *steal = 0; return; }  // 空节点返回两个 0
    int ln, ls, rn, rs;
    dfs(node->left, &ln, &ls);    // 递归处理左子树
    dfs(node->right, &rn, &rs);   // 递归处理右子树

    // 不偷当前节点的最大值 = max(l) + max(r)
    *no_steal = (ln > ls ? ln : ls) + (rn > rs ? rn : rs);

    // 偷当前节点的收益 = 左右子树各自不偷的最大值之和 + 当前节点价值
    *steal = node->val + ln + rn;
}

int rob(struct TreeNode* root) {
    int no_steal, steal;
    dfs(root, &no_steal, &steal);
    return no_steal > steal ? no_steal : steal;  // 取最大值
}
