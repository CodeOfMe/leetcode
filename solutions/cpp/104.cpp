// 104. Maximum Depth of Binary Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
    int depth(TreeNode* root, int d) {
        if (!root) return d;
        return max(depth(root->left, d + 1), depth(root->right, d + 1));
    }
public:
    int maxDepth(TreeNode* root) {
        return depth(root, 0);
    }
};
