// 513. Find Bottom Left Tree Value
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
public:
    // 逐层 BFS：每层第一个节点的值即该层最左值，最后一层的最左值即答案。
    int findBottomLeftValue(TreeNode* root) {
        vector<TreeNode*> bfs = {root};
        int left = root->val;
        while (!bfs.empty()) {
            left = bfs[0]->val;   // 当前层最左节点的值
            vector<TreeNode*> next;
            for (TreeNode* node : bfs) {
                if (node->left) next.push_back(node->left);
                if (node->right) next.push_back(node->right);
            }
            bfs = next;
        }
        return left;
    }
};
