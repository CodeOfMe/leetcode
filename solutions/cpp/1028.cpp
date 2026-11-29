// 1028. Recover a Tree From Preorder Traversal
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(nullptr), right(nullptr) {} };

class Solution {
public:
    // 解析前序字符串：每个节点前导 '-' 的个数即其深度。用 stack[d] 记录深度 d 的节点，
    // 新节点挂到 stack[d-1] 的 left（空）或 right（非空）。
    TreeNode* recoverFromPreorder(string S) {
        int n = (int)S.size();
        vector<TreeNode*> stack(n + 1, nullptr);
        TreeNode* root = nullptr;
        int i = 0;
        while (i < n) {
            int depth = 0;
            while (i < n && S[i] == '-') { depth++; i++; }
            int val = 0;
            while (i < n && isdigit(S[i])) { val = val * 10 + (S[i] - '0'); i++; }
            TreeNode* node = new TreeNode(val);
            if (depth == 0) {
                root = node;
            } else {
                TreeNode* parent = stack[depth - 1];
                if (parent->left == nullptr) parent->left = node;
                else parent->right = node;
            }
            stack[depth] = node;
        }
        return root;
    }
};
