// 687. Longest Univalue Path
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
    int longest;
    int traverse(TreeNode* node) {
        if (!node) return 0;
        int left_len = traverse(node->left);
        int right_len = traverse(node->right);
        int left = (node->left && node->left->val == node->val) ? left_len + 1 : 0;
        int right = (node->right && node->right->val == node->val) ? right_len + 1 : 0;
        longest = max(longest, left + right);
        return max(left, right);
    }
public:
    int longestUnivaluePath(TreeNode* root) {
        longest = 0;
        traverse(root);
        return longest;
    }
};
