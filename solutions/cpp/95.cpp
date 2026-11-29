// 95. Unique Binary Search Trees II
#include "common.h"
struct TreeNode { int val; TreeNode* left; TreeNode* right; TreeNode():val(0),left(nullptr),right(nullptr){} TreeNode(int x):val(x),left(nullptr),right(nullptr){} };
class Solution {
public:
    // 生成 1..n 的所有结构不同的二叉搜索树
    vector<TreeNode*> generateTrees(int n) {
        if (n == 0) return {};
        return dfs(1, n);
    }

private:
    // 构造值域 [l, r] 上的所有 BST
    vector<TreeNode*> dfs(int l, int r) {
        if (r < l) return { nullptr }; // 空子树用一个 NULL 占位

        vector<TreeNode*> arr;
        for (int m = l; m <= r; m++) { // 枚举每个可能的根节点值
            vector<TreeNode*> left = dfs(l, m - 1);   // 左子树所有情况
            vector<TreeNode*> right = dfs(m + 1, r);  // 右子树所有情况

            for (TreeNode* lNode : left) {
                for (TreeNode* rNode : right) {
                    TreeNode* node = new TreeNode(m); // 构造新的根节点
                    node->left = lNode;               // 连接左子树
                    node->right = rNode;              // 连接右子树
                    arr.push_back(node);              // 收集所有可能的树
                }
            }
        }
        return arr;
    }
};
