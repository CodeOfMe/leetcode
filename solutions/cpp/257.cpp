// 257. Binary Tree Paths
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
    // 深度优先搜索，遇到叶子节点就记录一条 "a->b->c" 形式的路径
    void dfs(TreeNode* node, string path, vector<string>& res) {
        if (!node->left && !node->right) {
            res.push_back(path);
            return;
        }
        if (node->left) {
            dfs(node->left, path + "->" + to_string(node->left->val), res);
        }
        if (node->right) {
            dfs(node->right, path + "->" + to_string(node->right->val), res);
        }
    }
public:
    vector<string> binaryTreePaths(TreeNode* root) {
        vector<string> res;
        if (!root) return res;        // 根为空直接返回
        dfs(root, to_string(root->val), res);
        return res;
    }
};
