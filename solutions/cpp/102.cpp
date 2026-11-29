// 102. Binary Tree Level Order Traversal
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
public:
    // 广度优先逐层遍历：q 为当前层节点，每层收集值后展开成下一层
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> res;
        vector<TreeNode*> q;
        if (root) q.push_back(root);
        while (!q.empty()) {
            vector<int> vals;
            for (TreeNode* node : q) vals.push_back(node->val);
            res.push_back(std::move(vals));
            vector<TreeNode*> nq;
            for (TreeNode* node : q) {
                if (node->left) nq.push_back(node->left);
                if (node->right) nq.push_back(node->right);
            }
            q = std::move(nq);
        }
        return res;
    }
};
