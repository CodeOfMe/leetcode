// 958. Check Completeness of a Binary Tree
#include "common.h"
struct TreeNode { int val; TreeNode* left; TreeNode* right; TreeNode(int x):val(x),left(nullptr),right(nullptr){} };
class Solution {
public:
    bool isCompleteTree(TreeNode* root) {
        // 层序遍历，遇到空节点后不应再出现非空节点
        queue<TreeNode*> q;
        q.push(root);
        bool seenNull = false;
        while (!q.empty()) {
            TreeNode* node = q.front(); q.pop();
            if (!node) { seenNull = true; continue; }
            if (seenNull) return false; // 空节点之后仍有非空节点
            q.push(node->left);
            q.push(node->right);
        }
        return true;
    }
};
