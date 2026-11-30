// 971. Flip Binary Tree To Match Preorder Traversal
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; };
class Solution {
public:
    vector<int> res;
    int idx;
    bool dfs(TreeNode* node, vector<int>& voyage) {
        if (!node) return true;
        if (idx >= (int)voyage.size() || node->val != voyage[idx]) return false;
        idx++;
        if (node->left && (idx >= (int)voyage.size() || node->left->val != voyage[idx])) {
            swap(node->left, node->right);
            res.push_back(node->val);
        }
        return dfs(node->left, voyage) && dfs(node->right, voyage);
    }
    vector<int> flipMatchVoyage(TreeNode* root, vector<int>& voyage) {
        res.clear();
        idx = 0;
        if (dfs(root, voyage)) return res;
        return {-1};
    }
};
