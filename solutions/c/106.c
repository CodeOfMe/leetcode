// 106. Construct Binary Tree from Inorder and Postorder Traversal
#include "common.h"

// 忠实还原 Python：后序末尾元素为当前根（对应 pop()），在中序里定位 ind，
// 先构建右子树 [ind+1,hi)，再构建左子树 [lo,ind)。
// postIdx 为全局消费的后序下标，从末尾递减。
static struct TreeNode* build(int* postorder, int* postIdx,
                              int* inorder, int lo, int hi) {
    if (lo >= hi) return NULL;
    int val = postorder[(*postIdx)--];
    int ind = lo;
    while (inorder[ind] != val) ind++;
    struct TreeNode* root = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    root->val = val; root->left = NULL; root->right = NULL;
    root->right = build(postorder, postIdx, inorder, ind + 1, hi);
    root->left = build(postorder, postIdx, inorder, lo, ind);
    return root;
}

struct TreeNode* buildTree(int* inorder, int inorderSize, int* postorder, int postorderSize) {
    int postIdx = postorderSize - 1;
    return build(postorder, &postIdx, inorder, 0, inorderSize);
}
