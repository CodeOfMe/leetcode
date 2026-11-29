// 113. Path Sum II
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
    vector<vector<int>> res;
    vector<int> path;
    // 先序遍历，residue 为根到父节点的和
    void traverse(TreeNode* node, int residue, int target) {
        if (!node) return;
        path.push_back(node->val);
        if (!node->left && !node->right && residue + node->val == target) {
            res.push_back(path);             // 命中，整条路径入结果
        } else {
            traverse(node->left, residue + node->val, target);
            traverse(node->right, residue + node->val, target);
        }
        path.pop_back();                     // 回溯
    }
public:
    // 查找所有根到叶子且路径和等于 targetSum 的路径
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        res.clear(); path.clear();
        traverse(root, 0, targetSum);
        return res;
    }
};
