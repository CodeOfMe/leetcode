// 572. Subtree of Another Tree
#include "common.h"

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
public:
    // 判断 t 是否为 s 的子树：序列化成字符串后判断子串包含关系
    bool isSubtree(TreeNode *s, TreeNode *t) {
        string sStr = traverse(s), tStr = traverse(t);
        return sStr.find(tStr) != string::npos;
    }

private:
    // 递归生成表示当前树结构的字符串，空节点用 "^" 表示
    string traverse(TreeNode *node) {
        if (!node) return "^";
        return "$" + to_string(node->val) + "?" + traverse(node->left) + "@" + traverse(node->right);
    }
};
