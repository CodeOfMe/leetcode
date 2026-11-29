// 103. Binary Tree Zigzag Level Order Traversal
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
public:
    // 逐层遍历，偶数层正序、奇数层倒序加入结果
    vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
        vector<vector<int>> res;
        vector<TreeNode*> q;
        if (root) q.push_back(root);
        int i = 0;   // 层号
        while (!q.empty()) {
            vector<int> vals;
            if (i % 2 == 0) {
                for (TreeNode* node : q) vals.push_back(node->val);
            } else {
                for (int k = (int)q.size() - 1; k >= 0; k--) vals.push_back(q[k]->val);
            }
            res.push_back(std::move(vals));
            vector<TreeNode*> nq;
            for (TreeNode* node : q) {
                if (node->left) nq.push_back(node->left);
                if (node->right) nq.push_back(node->right);
            }
            q = std::move(nq);
            i++;
        }
        return res;
    }
};
