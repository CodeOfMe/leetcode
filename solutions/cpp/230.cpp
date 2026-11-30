// 230. Kth Smallest Element in a BST
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
    int k;
    int res;
    // 中序遍历，计数器计到第 k 个时记录结果
    void dfs(TreeNode* root) {
        if (!root) return;
        if (k < target && root->left) dfs(root->left);
        k++;
        if (k == target) res = root->val;
        if (k < target && root->right) dfs(root->right);
    }
    int target;
public:
    Solution() : k(0), res(0), target(0) {}
    int kthSmallest(TreeNode* root, int k) {
        this->target = k;
        this->k = 0;
        this->res = 0;
        dfs(root);
        return res;
    }
};
