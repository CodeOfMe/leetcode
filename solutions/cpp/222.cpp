// 222. Count Complete Tree Nodes
#include "common.h"

struct TreeNode { int val; TreeNode* left; TreeNode* right; TreeNode(int x) : val(x), left(nullptr), right(nullptr) {} };

class Solution {
    // 沿左子链获取树的深度
    int getDepth(TreeNode* root) {
        if (!root) return 0;
        return 1 + getDepth(root->left);
    }
public:
    // 计算节点总数：左右深度相同则左子树为满树，否则右子树为满树
    int countNodes(TreeNode* root) {
        if (!root) return 0;
        int l = getDepth(root->left);
        int r = getDepth(root->right);
        if (l == r)
            return (1 << l) + countNodes(root->right);
        return (1 << r) + countNodes(root->left);
    }
};
