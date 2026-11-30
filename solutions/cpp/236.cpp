// 236. Lowest Common Ancestor of a Binary Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(nullptr), right(nullptr) {} };

class Solution {
public:
    // 普通二叉树：DFS 建立父指针表，再走 p 的祖先链求交
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        unordered_map<TreeNode*, TreeNode*> parent;  // 记录每个节点的父节点
        vector<TreeNode*> stack = {root};            // 用栈做深度优先搜索
        parent[root] = nullptr;
        while (!parent.count(p) || !parent.count(q)) {
            TreeNode* node = stack.back();
            stack.pop_back();
            if (node->left)  { parent[node->left]  = node; stack.push_back(node->left); }
            if (node->right) { parent[node->right] = node; stack.push_back(node->right); }
        }
        unordered_set<TreeNode*> ancestors;          // 记录 p 的所有祖先
        while (p) { ancestors.insert(p); p = parent[p]; }
        while (!ancestors.count(q)) q = parent[q];   // 沿 q 的父链上溯求交
        return q;
    }
};
