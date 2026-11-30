// 671. Second Minimum Node In a Binary Tree
#include "common.h"

struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
public:
    // 深度优先搜索，更新严格大于根值的第二小值
    void dfs(TreeNode *node, int rootVal, int &sec) {
        if (!node) return;
        dfs(node->left, rootVal, sec);
        dfs(node->right, rootVal, sec);
        if (rootVal < node->val && node->val < sec) {
            sec = node->val;
        }
    }

    int findSecondMinimumValue(TreeNode *root) {
        int sec = INT_MAX;
        if (root) dfs(root, root->val, sec);
        return sec < INT_MAX ? sec : -1;
    }
};
