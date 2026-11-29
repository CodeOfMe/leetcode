// 145. Binary Tree Postorder Traversal
#include "common.h"

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
public:
    // 后序遍历：先序(根右左)再反转即得根左右的后序结果
    vector<int> postorderTraversal(TreeNode* root) {
        vector<int> ret;
        vector<TreeNode*> stack;
        if (root) stack.push_back(root);
        while (!stack.empty()) {
            TreeNode* node = stack.back();
            stack.pop_back();
            ret.push_back(node->val);
            // 依次压入右、左子节点，保证先处理左子树
            if (node->right) stack.push_back(node->right);
            if (node->left) stack.push_back(node->left);
        }
        // 反转得到后序结果
        reverse(ret.begin(), ret.end());
        return ret;
    }
};
