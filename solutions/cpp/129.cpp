// 129. Sum Root to Leaf Numbers
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
    int res = 0;
    // DFS 累加路径数值：每下一层 cur*10+node->val，叶子处计入 res
    void traverse(TreeNode* node, int cur) {
        if (!node) return;
        cur = cur * 10 + node->val;
        if (!node->left && !node->right) {   // 叶子：把路径数值加入结果
            res += cur;
            return;
        }
        traverse(node->left, cur);
        traverse(node->right, cur);
    }
public:
    // 计算根到各叶子所组成数字之和
    int sumNumbers(TreeNode* root) {
        res = 0;
        traverse(root, 0);
        return res;
    }
};
