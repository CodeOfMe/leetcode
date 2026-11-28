// 94. Binary Tree Inorder Traversal
#include "common.h"
struct TreeNode { int val; TreeNode* left; TreeNode* right; TreeNode():val(0),left(nullptr),right(nullptr){} };
class Solution {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> out; stack<TreeNode*> st; TreeNode* cur = root;
        while (cur || !st.empty()) {
            while (cur) { st.push(cur); cur = cur->left; }
            cur = st.top(); st.pop();
            out.push_back(cur->val);
            cur = cur->right;
        }
        return out;
    }
};
