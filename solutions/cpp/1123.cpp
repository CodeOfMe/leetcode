// 1123. 最深叶节点的最近公共祖先
#include "common.h"
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};
class Solution {
public:
    // 找到最深叶子节点的最近公共祖先
    TreeNode* lcaDeepestLeaves(TreeNode* root) {
        return helper(root).second;
    }

private:
    // 辅助函数，返回子树的最大深度和该最大深度下的最近公共祖先
    pair<int, TreeNode*> helper(TreeNode* root) {
        if (!root) return {0, nullptr};  // 空节点时，深度为0，公共祖先是None

        auto [d1, lca1] = helper(root->left);   // 左子树的深度与最近公共祖先
        auto [d2, lca2] = helper(root->right);  // 右子树的深度与最近公共祖先

        TreeNode* node;
        if (d1 > d2) {
            node = lca1;  // 如果左子树更深，则当前最深叶子结点的最近公共祖先在左子树
        } else if (d1 < d2) {
            node = lca2;  // 右子树更深，右子树的情况同理
        } else {
            node = root;  // 深度相同，说明当前节点就是最深叶子节点的最近公共祖先
        }

        return {max(d1, d2) + 1, node};  // 返回较大深度加1及对应的最近公共祖先
    }
};
