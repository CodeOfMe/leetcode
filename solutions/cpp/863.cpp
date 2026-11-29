// 863. All Nodes Distance K in Binary Tree
#include "common.h"

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

class Solution {
    unordered_map<TreeNode*, vector<TreeNode*>> adj; // 邻接表
    unordered_set<TreeNode*> visited;                // 访问标记
    vector<int> res;

    // 构建邻接表，父子双向连边
    void dfs(TreeNode* node) {
        if (node->left) {
            adj[node].push_back(node->left);
            adj[node->left].push_back(node);
            dfs(node->left);
        }
        if (node->right) {
            adj[node].push_back(node->right);
            adj[node->right].push_back(node);
            dfs(node->right);
        }
    }

    // DFS 查找距离 K 的节点，d 为当前深度
    void dfs2(TreeNode* node, int d, int K) {
        if (d < K) {
            visited.insert(node);
            for (TreeNode* v : adj[node])
                if (!visited.count(v)) dfs2(v, d + 1, K);
            visited.erase(node); // 回溯
        } else {
            res.push_back(node->val);
        }
    }

public:
    vector<int> distanceK(TreeNode* root, TreeNode* target, int K) {
        dfs(root);
        dfs2(target, 0, K);
        return res;
    }
};
