// 1145. Binary Tree Coloring Game
#include "common.h"

struct TreeNode { int val; TreeNode* left; TreeNode* right; TreeNode(int x): val(x), left(nullptr), right(nullptr) {} };

class Solution {
public:
    int c[2]; // 目标节点 x 的左右子树节点数
    int x;

    // 递归统计每个子树节点数，找到值为 x 的节点记录其左右子树大小
    int count(TreeNode* node) {
        if (!node) return 0;
        int l = count(node->left), r = count(node->right);
        if (node->val == x) { c[0] = l; c[1] = r; }
        return l + r + 1;
    }

    bool btreeGameWinningMove(TreeNode* root, int n, int x) {
        this->x = x; c[0] = c[1] = 0;
        int total_nodes = count(root);
        // 剩余部分（非 x 所在子树）= total - c[0] - c[1] - 1
        int rest = total_nodes - c[0] - c[1] - 1;
        return total_nodes / 2 < max({c[0], c[1], rest});
    }
};
