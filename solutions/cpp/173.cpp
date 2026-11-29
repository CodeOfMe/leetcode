// 173. Binary Search Tree Iterator
#include "common.h"
struct TreeNode { int val; TreeNode* left; TreeNode* right; TreeNode():val(0),left(nullptr),right(nullptr){} };

class BSTIterator {
    stack<TreeNode*> st;
    // 将当前节点及其所有左子节点压栈
    void pushAll(TreeNode* node) {
        while (node) { st.push(node); node = node->left; }
    }
public:
    BSTIterator(TreeNode* root) { pushAll(root); }

    // 弹出栈顶即为下一个最小值，再把它的右子树压栈
    int next() {
        TreeNode* cur = st.top(); st.pop();
        pushAll(cur->right);
        return cur->val;
    }

    bool hasNext() { return !st.empty(); }
};
