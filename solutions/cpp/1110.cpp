// 1110. 删点成林
#include "common.h"
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};
class Solution {
public:
    // 删除给定值节点的二叉树中指定值的节点，并返回新的树根列表
    vector<TreeNode*> delNodes(TreeNode* root, vector<int>& to_delete) {
        vector<TreeNode*> res;
        unordered_set<int> blacklist(to_delete.begin(), to_delete.end());  // 转换为集合提高查找效率
        dfs(root, nullptr, res, blacklist);  // 从根节点开始搜索

        // 如果根节点不被删除，则加入结果集
        if (root && blacklist.count(root->val) == 0) {
            res.push_back(root);
        }

        return res;
    }

private:
    // 深度优先搜索，判断当前节点是否保留或删除
    // 返回当前节点是否被删除（false 表示被删除）
    bool dfs(TreeNode* node, TreeNode* parent, vector<TreeNode*>& res, unordered_set<int>& blacklist) {
        if (!node) return true;

        // 递归处理左右子树
        dfs(node->left, node, res, blacklist);
        dfs(node->right, node, res, blacklist);

        // 如果当前节点值在待删除集合中，进行删除操作
        if (blacklist.count(node->val)) {
            if (parent && parent->left == node)
                parent->left = nullptr;
            else if (parent)
                parent->right = nullptr;

            // 将子树加入结果集
            if (node->left) res.push_back(node->left);
            if (node->right) res.push_back(node->right);

            return false;
        }

        return true;
    }
};
