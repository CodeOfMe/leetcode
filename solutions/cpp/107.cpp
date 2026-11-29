// 107. Binary Tree Level Order Traversal II
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
public:
    // 广度优先逐层收集每层节点值，最后逆序返回（从底到顶）
    vector<vector<int>> levelOrderBottom(TreeNode* root) {
        vector<vector<int>> levels;
        vector<TreeNode*> q;
        if (root) q.push_back(root);
        while (!q.empty()) {
            vector<int> vals;
            for (TreeNode* node : q) vals.push_back(node->val);
            levels.push_back(std::move(vals));
            vector<TreeNode*> nq;
            for (TreeNode* node : q) {
                if (node->left) nq.push_back(node->left);
                if (node->right) nq.push_back(node->right);
            }
            q = std::move(nq);
        }
        reverse(levels.begin(), levels.end());
        return levels;
    }
};
