// 889. Construct Binary Tree from Preorder and Postorder Traversal
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(nullptr), right(nullptr) {} };
class Solution {
public:
    // 用前序区间 [pl,ph) 与后序区间 [ol,oh) 还原子树
    TreeNode* build(vector<int>& pre, vector<int>& post, int pl, int ph, int ol, int oh) {
        if (pl >= ph) return nullptr;                  // pre 为空
        TreeNode* root = new TreeNode(pre[pl]);        // pre.pop(0) 作根
        int p = pl + 1;                                // 新的前序头
        int q = oh - 1;                                // post.pop() 移除根对应的尾
        if (p < ph) {                                  // pre 仍非空
            if (pre[p] == post[q - 1]) {               // 左子树前序首 == 后序尾，整段归左
                root->left = build(pre, post, p, ph, ol, q);
            } else {
                int l = ol; while (post[l] != pre[p]) l++;              // post.index(pre[0])
                int r = p;  while (pre[r] != post[q - 1]) r++;          // pre.index(post[-1])
                root->left  = build(pre, post, p, r, ol, l + 1);
                root->right = build(pre, post, r, ph, l + 1, q);
            }
        }
        return root;
    }

    TreeNode* constructFromPrePost(vector<int>& pre, vector<int>& post) {
        return build(pre, post, 0, (int)pre.size(), 0, (int)post.size());
    }
};
