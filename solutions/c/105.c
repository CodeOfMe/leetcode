// 105. Construct Binary Tree from Preorder and Inorder Traversal
#include "common.h"

// 忠实还原 Python：先序首元素为当前根，在中序里定位其位置 ind，
// 左子树由中序 [lo,ind) 构建，右子树由 [ind+1,hi) 构建。
// preIdx 为全局消费的先序下标（对应 Python 的 pop(0)）。
static struct TreeNode* build(int* preorder, int* preIdx,
                              int* inorder, int lo, int hi) {
    if (lo >= hi) return NULL;
    int val = preorder[(*preIdx)++];
    int ind = lo;
    while (inorder[ind] != val) ind++;
    struct TreeNode* root = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    root->val = val; root->left = NULL; root->right = NULL;
    root->left = build(preorder, preIdx, inorder, lo, ind);
    root->right = build(preorder, preIdx, inorder, ind + 1, hi);
    return root;
}

struct TreeNode* buildTree(int* preorder, int preorderSize, int* inorder, int inorderSize) {
    int preIdx = 0;
    return build(preorder, &preIdx, inorder, 0, inorderSize);
}
