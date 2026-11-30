// 655. Print Binary Tree
#include "common.h"

struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
    // 计算列数（宽度）：Python 里命名为 height
    int traverse(TreeNode* node) {
        if (!node) return 0;
        return max(traverse(node->left), traverse(node->right)) * 2 + 1;
    }
public:
    vector<vector<string>> printTree(TreeNode* root) {
        int width = traverse(root);
        vector<vector<string>> res;
        if (!root) return res;
        // stack 存节点，posMap 存每个节点所在列（对应 Python 的 dic，按指针索引）
        vector<TreeNode*> stack{root};
        unordered_map<TreeNode*, int> dic{{root, width / 2}};
        int padding = width / 2;
        while (!stack.empty()) {
            vector<string> out(width, "");
            vector<TreeNode*> tmp;
            padding = padding / 2;
            for (TreeNode* node : stack) {
                out[dic[node]] = to_string(node->val);
                if (node->left) { dic[node->left] = dic[node] - padding - 1; tmp.push_back(node->left); }
                if (node->right) { dic[node->right] = dic[node] + padding + 1; tmp.push_back(node->right); }
            }
            res.push_back(out);
            stack = tmp;
        }
        return res;
    }
};
