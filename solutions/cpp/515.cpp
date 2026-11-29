// 515. Find Largest Value in Each Tree Row
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
public:
    // 给定二叉树根节点，返回每一层中的最大值。逐层 BFS，每层取节点值的最大值。
    vector<int> largestValues(TreeNode* root) {
        vector<int> res;
        vector<TreeNode*> q;
        if (root) q.push_back(root);
        while (!q.empty()) {
            int mx = q[0]->val;
            for (TreeNode* node : q) mx = max(mx, node->val); // 当前层最大值
            res.push_back(mx);
            vector<TreeNode*> next;
            for (TreeNode* node : q) {
                if (node->left) next.push_back(node->left);
                if (node->right) next.push_back(node->right);
            }
            q = next;
        }
        return res;
    }
};
