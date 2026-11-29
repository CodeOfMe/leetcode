// 652. Find Duplicate Subtrees
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
    unordered_map<string, vector<TreeNode*>> nodes;  // 子树结构字符串 -> 节点列表
    // DFS：构造子树结构字符串并登记，返回该结构字符串
    string dfs(TreeNode* root) {
        if (!root) return "null";
        string structStr = to_string(root->val) + "," + dfs(root->left) + "," + dfs(root->right);
        nodes[structStr].push_back(root);
        return structStr;
    }
public:
    // 返回所有出现多次的子树的首个根节点
    vector<TreeNode*> findDuplicateSubtrees(TreeNode* root) {
        nodes.clear();
        dfs(root);
        vector<TreeNode*> res;
        for (auto& kv : nodes)
            if (kv.second.size() > 1) res.push_back(kv.second[0]);
        return res;
    }
};
