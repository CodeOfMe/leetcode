// 450. Delete Node in a BST
#include "common.h"

// 二叉搜索树删除操作（忠实还原 Python：在位修改并递归返回子树引用）
struct TreeNode* deleteNode(struct TreeNode* root, int key) {
    if (!root) return NULL;
    if (root->val > key) {
        root->left = deleteNode(root->left, key); // key 在左子树
    } else if (root->val < key) {
        root->right = deleteNode(root->right, key); // key 在右子树
    } else {
        // 命中待删节点
        if (!root->right) { struct TreeNode* l = root->left; return l; }
        else if (!root->left) { struct TreeNode* r = root->right; return r; }
        else {
            // 用右子树最小值替换，再删除右子树里那个最小节点
            struct TreeNode* tmp = root->right;
            int mini = tmp->val;
            while (tmp->left) { tmp = tmp->left; mini = tmp->val; }
            root->val = mini;
            root->right = deleteNode(root->right, mini);
        }
    }
    return root;
}
