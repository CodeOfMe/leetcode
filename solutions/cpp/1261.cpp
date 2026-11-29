// 1261. Find Elements in a Contaminated Binary Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; };

class FindElements {
    unordered_set<int> nums; // 还原后的所有节点值

    // 按 contaminated 规则还原：左子 = 2*real+1，右子 = 2*real+2
    void dfs(TreeNode* node, int real) {
        if (!node) return;
        node->val = real;
        nums.insert(real);
        dfs(node->left, real * 2 + 1);
        dfs(node->right, real * 2 + 2);
    }
public:
    FindElements(TreeNode* root) { dfs(root, 0); }

    bool find(int target) { return nums.count(target) > 0; }
};
