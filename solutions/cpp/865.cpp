// 865. Smallest Subtree with all the Deepest Nodes
#include "common.h"

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

class Solution {
    int l = 0;                          // 最大深度
    unordered_set<int> nodes;           // 最深叶子节点值集合
    TreeNode* res = NULL;

    // 第一次 DFS：记录最大深度及该深度上所有节点值
    void dfs(TreeNode* node, int depth) {
        if (node) {
            if (depth > l) {
                nodes = {node->val};
                l = depth;
            } else if (depth == l) {
                nodes.insert(node->val);
            }
            dfs(node->left, depth + 1);
            dfs(node->right, depth + 1);
        }
    }

    // 第二次 DFS：返回子树里的值集合；覆盖全部最深值时记录答案并清空
    unordered_set<int> dfs2(TreeNode* node) {
        if (!node) return {};
        unordered_set<int> left = dfs2(node->left);
        unordered_set<int> right = dfs2(node->right);
        unordered_set<int> total = left;
        for (int v : right) total.insert(v);
        total.insert(node->val);
        bool cover = true;
        for (int v : nodes) if (!total.count(v)) { cover = false; break; }
        if (cover) {
            res = node; // 包含全部最深叶子的最小子树根
            return {};
        }
        return total;
    }

public:
    TreeNode* subtreeWithAllDeepest(TreeNode* root) {
        dfs(root, 0);
        dfs2(root);
        return res;
    }
};
