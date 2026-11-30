// 938. Range Sum of BST
#include "common.h"

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

class Solution {
public:
    int rangeSumBST(TreeNode* root, int low, int high) {
        // 中序递归：命中范围就累加节点值，否则只向可能越界的子树继续
        if (!root) return 0;
        int l = rangeSumBST(root->left, low, high);
        int r = rangeSumBST(root->right, low, high);
        if (low <= root->val && root->val <= high) return l + r + root->val;
        return l + r;
    }
};
