// 129. Sum Root to Leaf Numbers
#include "common.h"

// DFS 累加路径数值：每下一层把 cur*10+node->val，叶子处计入 res
static void traverse(struct TreeNode* node, int cur, int* res) {
    if (!node) return;
    cur = cur * 10 + node->val;            // 累加当前节点值到路径数值
    if (!node->left && !node->right) {     // 叶子：把路径数值加入结果
        *res += cur;
        return;
    }
    traverse(node->left, cur, res);
    traverse(node->right, cur, res);
}

// 计算根到各叶子所组成数字之和
int sumNumbers(struct TreeNode* root) {
    int res = 0;
    traverse(root, 0, &res);
    return res;
}
