// 653. Two Sum IV - Input is a BST
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
    unordered_set<int> dic;  // 记录已访问的节点值
    bool traverse(TreeNode* node, int k) {
        if (!node) return false;
        int diff = k - node->val;
        if (dic.count(diff)) return true;
        dic.insert(node->val);
        return traverse(node->left, k) || traverse(node->right, k);
    }
public:
    bool findTarget(TreeNode* root, int k) {
        dic.clear();
        return traverse(root, k);
    }
};
