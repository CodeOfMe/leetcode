// 538. Convert BST to Greater Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x):val(x),left(nullptr),right(nullptr){} };
class Solution {
public:
    // 忠实移植 Python：反序中序遍历（右->根->左），累加和 residue 更新节点值。
    int residue;

    void traverse(TreeNode* node) {
        if (!node) return;
        traverse(node->right);
        node->val += residue;
        residue = node->val;
        traverse(node->left);
    }

    TreeNode* convertBST(TreeNode* root) {
        residue = 0;
        traverse(root);
        return root;
    }
};
