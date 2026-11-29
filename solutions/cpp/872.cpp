// 872. Leaf-Similar Trees
#include "common.h"

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

class Solution {
    // DFS 收集叶子节点值（按从左到右顺序）
    void dfs(TreeNode* node, vector<int>& arr) {
        if (node) {
            if (!node->left && !node->right) arr.push_back(node->val); // 叶子节点
            dfs(node->left, arr);
            dfs(node->right, arr);
        }
    }
public:
    // 判断两棵树的叶子序列是否相同
    bool leafSimilar(TreeNode* root1, TreeNode* root2) {
        vector<int> a1, a2;
        dfs(root1, a1);
        dfs(root2, a2);
        return a1 == a2;
    }
};
