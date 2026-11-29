// 1080. Insufficient Nodes in Root to Leaf Paths
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; };
class Solution {
public:
    // 检查并修剪树，使得所有从根到叶的路径上的节点值之和至少为给定的限制。
    TreeNode* sufficientSubset(TreeNode* root, int limit) {
        if (!root->left && !root->right) {
            // 叶子节点：若其值不满足剩余限制则删除
            return root->val < limit ? nullptr : root;
        }
        if (root->left)
            // 递归处理左子树，并更新路径和
            root->left = sufficientSubset(root->left, limit - root->val);
        if (root->right)
            // 递归处理右子树，并更新路径和
            root->right = sufficientSubset(root->right, limit - root->val);
        // 若左右子节点都被修剪掉，则该节点可被移除
        return (root->left || root->right) ? root : nullptr;
    }
};
