// 889. Construct Binary Tree from Preorder and Postorder Traversal
#include "common.h"

// 用前序区间 [preLo,preHi) 与后序区间 [postLo,postHi) 还原子树
static struct TreeNode* build(int* pre, int* post, int preLo, int preHi, int postLo, int postHi) {
    if (preLo >= preHi) return NULL;                       // pre 为空
    struct TreeNode* root = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    root->val = pre[preLo];                                // pre.pop(0) 作根
    root->left = root->right = NULL;
    int p = preLo + 1;                                     // 新的前序头
    int q = postHi - 1;                                    // post.pop() 移除根对应的尾
    if (p < preHi) {                                       // pre 仍非空
        if (pre[p] == post[q - 1]) {                       // 左子树前序首 == 后序尾，整段归左
            root->left = build(pre, post, p, preHi, postLo, q);
        } else {
            int l = postLo; while (l < q && post[l] != pre[p]) l++;           // post.index(pre[0])
            int r = p;      while (r < preHi && pre[r] != post[q - 1]) r++;   // pre.index(post[-1])
            root->left  = build(pre, post, p, r, postLo, l + 1);
            root->right = build(pre, post, r, preHi, l + 1, q);
        }
    }
    return root;
}

struct TreeNode* constructFromPrePost(int* pre, int preSize, int* post, int postSize) {
    return build(pre, post, 0, preSize, 0, postSize);
}
