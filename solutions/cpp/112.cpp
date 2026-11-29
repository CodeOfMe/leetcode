// 112. Path Sum
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
public:
    // 是否存在根到叶子的路径，其节点值之和等于 targetSum
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (!root) return false;             // 根为空返回 false
        targetSum -= root->val;              // 减去当前节点值
        // 到达叶子且剩余为 0，找到符合条件路径
        if (!root->left && !root->right && targetSum == 0) return true;
        return hasPathSum(root->left, targetSum) || hasPathSum(root->right, targetSum);
    }
};
