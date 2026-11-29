// 606. Construct String from Binary Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
public:
    // 将二叉树转换为字符串表示形式。
    // 忠实移植 Python 原解：右子树部分在原代码里带一个字面量 '.'。
    string tree2str(TreeNode* t) {
        if (!t) return "";

        // 树节点的值
        string parent = to_string(t->val);

        // 左子树部分
        string left = "";
        if (t->left || t->right)
            left = "(" + tree2str(t->left) + ")";

        // 右子树部分（原 Python 里带一个字面量 '.'）
        string right = "";
        if (t->right)
            right = "(." + tree2str(t->right) + ")";

        // 返回完整的字符串表示形式
        return parent + left + right;
    }
};
