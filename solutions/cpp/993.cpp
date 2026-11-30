// 993. Cousins in Binary Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; };
class Solution {
public:
    // DFS 找出目标节点的深度与父节点。
    bool dfs(TreeNode* node, TreeNode* parent, int depth, int target, int& outDepth, TreeNode*& outParent) {
        if (!node) return false;
        if (node->val == target) { outDepth = depth; outParent = parent; return true; }
        if (dfs(node->left, node, depth + 1, target, outDepth, outParent)) return true;
        return dfs(node->right, node, depth + 1, target, outDepth, outParent);
    }
    bool isCousins(TreeNode* root, int x, int y) {
        int dx = -1, dy = -1;
        TreeNode *px = nullptr, *py = nullptr;
        bool fx = dfs(root, nullptr, 0, x, dx, px);
        bool fy = dfs(root, nullptr, 0, y, dy, py);
        return fx && fy && dx == dy && px != py;
    }
};
