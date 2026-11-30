// 437. Path Sum III
#include "common.h"
struct TreeNode { int val; TreeNode* left; TreeNode* right; TreeNode():val(0),left(nullptr),right(nullptr){} };

// 寻找二叉树中和为 target 的路径数量。
// dic[node] 保存以该节点结尾的所有路径和，递归时把父节点的路径和列表传下来。
class Solution {
public:
    int pathSum(TreeNode* root, int targetSum) {
        int res = 0;
        traverse(root, {}, targetSum, res);
        return res;
    }

private:
    void traverse(TreeNode* node, const vector<int>& parent, int target, int& res) {
        if (!node) return;
        vector<int> cur;
        cur.reserve(parent.size() + 1);
        cur.push_back(node->val);
        if (node->val == target) res++;
        for (int p : parent) {
            int v = p + node->val;
            cur.push_back(v);
            if (v == target) res++;
        }
        traverse(node->left, cur, target, res);
        traverse(node->right, cur, target, res);
    }
};
