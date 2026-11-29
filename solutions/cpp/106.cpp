// 106. Construct Binary Tree from Inorder and Postorder Traversal
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
    // 后序末尾元素为根，在中序里定位 ind，先右子树 [ind+1,hi)，再左子树 [lo,ind)
    TreeNode* build(vector<int>& postorder, int& postIdx, vector<int>& inorder, int lo, int hi) {
        if (lo >= hi) return nullptr;
        int val = postorder[postIdx--];
        int ind = lo;
        while (inorder[ind] != val) ind++;
        TreeNode* root = new TreeNode(val);
        root->right = build(postorder, postIdx, inorder, ind + 1, hi);
        root->left = build(postorder, postIdx, inorder, lo, ind);
        return root;
    }
public:
    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        int postIdx = (int)postorder.size() - 1;
        return build(postorder, postIdx, inorder, 0, (int)inorder.size());
    }
};
