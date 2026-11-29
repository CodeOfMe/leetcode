// 1161. Maximum Level Sum of a Binary Tree
#include "common.h"
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};
class Solution {
public:
    int maxLevelSum(TreeNode* root) {
        if (!root) return 0;
        int bestSum = INT_MIN, bestLevel = 1, level = 0;
        vector<TreeNode*> q{root};
        while (!q.empty()) {
            int s = 0;
            vector<TreeNode*> nxt;
            for (TreeNode* node : q) {
                s += node->val;
                if (node->left) nxt.push_back(node->left);
                if (node->right) nxt.push_back(node->right);
            }
            level++;
            // 只在严格更大时更新，保证同和取最小层号
            if (s > bestSum) { bestSum = s; bestLevel = level; }
            q = move(nxt);
        }
        return bestLevel;
    }
};
