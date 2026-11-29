// 1008. Construct Binary Search Tree from Preorder Traversal
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
public:
    // 用栈维护当前父节点链，O(n) 先序构建 BST
    TreeNode* bstFromPreorder(vector<int>& preorder) {
        TreeNode* root = new TreeNode(preorder[0]);
        vector<TreeNode*> stack{root};
        for (int i = 1; i < (int)preorder.size(); i++) {
            int value = preorder[i];
            if (value < stack.back()->val) {
                stack.back()->left = new TreeNode(value);
                stack.push_back(stack.back()->left);
            } else {
                TreeNode* last = nullptr;
                while (!stack.empty() && stack.back()->val < value) {
                    last = stack.back(); stack.pop_back();
                }
                last->right = new TreeNode(value);
                stack.push_back(last->right);
            }
        }
        return root;
    }
};
