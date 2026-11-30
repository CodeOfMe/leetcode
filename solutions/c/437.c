// 437. Path Sum III
#include "common.h"

// 寻找二叉树中和为 target 的路径数量。
// 忠实还原 Python 思路：dic[node] 保存以该节点结尾的所有路径和，
// 递归时把父节点的路径和列表传下来，逐个加上当前节点值并统计目标和。
static void traverse(struct TreeNode* node, const int* parentSums, int parentN, int target, int* res) {
    if (!node) return;

    // dic[node] = [node.val]，再追加父节点各路径和 + node.val
    int cap = parentN + 1;
    int* cur = (int*)malloc(sizeof(int) * cap);
    int n = 0;
    cur[n++] = node->val;
    if (node->val == target) (*res)++;

    for (int i = 0; i < parentN; i++) {
        int v = parentSums[i] + node->val;
        cur[n++] = v;
        if (v == target) (*res)++;
    }

    traverse(node->left, cur, n, target, res);
    traverse(node->right, cur, n, target, res);
    free(cur);
}

int pathSum(struct TreeNode* root, int targetSum) {
    int res = 0;
    traverse(root, NULL, 0, targetSum, &res);
    return res;
}
