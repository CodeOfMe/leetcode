// 105. Construct Binary Tree from Preorder and Inorder Traversal
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
    // 先序首元素为根，在中序里定位 ind，左子树 [lo,ind)，右子树 [ind+1,hi)
    TreeNode* build(vector<int>& preorder, int& preIdx, vector<int>& inorder, int lo, int hi) {
        if (lo >= hi) return nullptr;
        int val = preorder[preIdx++];
        int ind = lo;
        while (inorder[ind] != val) ind++;
        TreeNode* root = new TreeNode(val);
        root->left = build(preorder, preIdx, inorder, lo, ind);
        root->right = build(preorder, preIdx, inorder, ind + 1, hi);
        return root;
    }
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        int preIdx = 0;
        return build(preorder, preIdx, inorder, 0, (int)inorder.size());
    }
};
