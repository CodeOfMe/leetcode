// 450. Delete Node in a BST
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
public:
    // 二叉搜索树删除：命中后用右子树最小值替换并递归删除该最小节点
    TreeNode* deleteNode(TreeNode* root, int key) {
        if (!root) return NULL;
        if (root->val > key) {
            root->left = deleteNode(root->left, key);   // key 在左子树
        } else if (root->val < key) {
            root->right = deleteNode(root->right, key); // key 在右子树
        } else {
            if (!root->right) return root->left;
            else if (!root->left) return root->right;
            else {
                TreeNode* tmp = root->right;
                int mini = tmp->val;
                while (tmp->left) { tmp = tmp->left; mini = tmp->val; }
                root->val = mini;
                root->right = deleteNode(root->right, mini);
            }
        }
        return root;
    }
};
