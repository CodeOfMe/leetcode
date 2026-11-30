// 993. Cousins in Binary Tree
#include "common.h"

// DFS 找出 x、y 的深度与父节点。堂兄弟条件：深度相同且父节点不同。
static bool dfs(struct TreeNode* node, struct TreeNode* parent, int depth, int target,
                int* outDepth, struct TreeNode** outParent) {
    if (!node) return false;
    if (node->val == target) { *outDepth = depth; *outParent = parent; return true; }
    if (dfs(node->left, node, depth + 1, target, outDepth, outParent)) return true;
    return dfs(node->right, node, depth + 1, target, outDepth, outParent);
}

bool isCousins(struct TreeNode* root, int x, int y) {
    int dx = -1, dy = -1;
    struct TreeNode *px = NULL, *py = NULL;
    bool fx = dfs(root, NULL, 0, x, &dx, &px);
    bool fy = dfs(root, NULL, 0, y, &dy, &py);
    // 注意 root 没有父节点（NULL），x、y 都非 root，故其父节点必然存在且非空。
    return fx && fy && dx == dy && px != py;
}
