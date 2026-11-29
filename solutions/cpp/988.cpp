// 988. Smallest String Starting From Leaf
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; };
class Solution {
public:
    string res = "";
    void dfs(TreeNode* root, string s) {
        s = char('a' + root->val) + s;  // 前插当前节点字符
        if (!root->left && !root->right) {
            // 到达叶子：取字典序较小者
            if (res.empty() || s < res) res = s;
        } else {
            if (root->left) dfs(root->left, s);
            if (root->right) dfs(root->right, s);
        }
    }
    string smallestFromLeaf(TreeNode* root) {
        dfs(root, "");
        return res;
    }
};
