// 530. Minimum Absolute Difference in BST
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x):val(x),left(nullptr),right(nullptr){} };
class Solution {
public:
    // 忠实移植 Python：dfs 返回子树 (最小值, 最大值)，空树返回 (+inf, -inf)，res 记录最小差。
    long long res;

    pair<int,int> dfs(TreeNode* node) {
        if (!node) return {INT_MAX, INT_MIN};   // sys.maxsize, -sys.maxsize
        auto [lMn, lMx] = dfs(node->left);
        auto [rMn, rMx] = dfs(node->right);
        // 空子树的极值哨兵用 long long 防溢出（这些差值很大不会被选为最小值）
        long long a = (long long)node->val - lMx;
        long long b = (long long)rMn - node->val;
        if (a < res) res = a;
        if (b < res) res = b;
        return {std::min(node->val, lMn), std::max(node->val, rMx)};
    }

    int getMinimumDifference(TreeNode* root) {
        res = INT_MAX;
        dfs(root);
        return (int)res;
    }
};
