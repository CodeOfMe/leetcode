// 637. Average of Levels in Binary Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
public:
    // 广度优先逐层遍历，记录每层平均值
    vector<double> averageOfLevels(TreeNode* root) {
        vector<double> avg;
        vector<TreeNode*> q;
        if (root) q.push_back(root);
        while (!q.empty()) {
            long long sm = 0;
            for (TreeNode* node : q) sm += node->val;
            avg.push_back((double)sm / q.size());
            vector<TreeNode*> nq;
            for (TreeNode* node : q) {
                if (node->left) nq.push_back(node->left);
                if (node->right) nq.push_back(node->right);
            }
            q = std::move(nq);
        }
        return avg;
    }
};
