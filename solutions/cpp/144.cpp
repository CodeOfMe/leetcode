// 144. Binary Tree Preorder Traversal
#include "common.h"
struct TreeNode { int val; TreeNode* left; TreeNode* right; TreeNode():val(0),left(nullptr),right(nullptr){} };

// 忠实移植 Python 的队列法：res 始终维护成先序顺序，q 为当前层待展开节点。
// 对每个 node，把右孩子插到 res 中 node 之后，再把左孩子插到 node 之后，
// 于是 res 变成 node, left, right 的先序排列；tmp 收集下一层节点。
class Solution {
public:
    vector<int> preorderTraversal(TreeNode* root) {
        vector<TreeNode*> res{root}, q{root};
        auto anyNonNull = [](const vector<TreeNode*>& v) {
            for (auto* p : v) if (p) return true;
            return false;
        };
        auto indexOf = [&res](TreeNode* node) {
            return (int)(find(res.begin(), res.end(), node) - res.begin());
        };
        while (anyNonNull(q)) {
            vector<TreeNode*> tmp;
            for (auto* node : q) {
                if (!node) continue;
                if (node->right) { res.insert(res.begin() + indexOf(node) + 1, node->right); tmp.push_back(node->right); }
                if (node->left) {
                    res.insert(res.begin() + indexOf(node) + 1, node->left);
                    // tmp.insert(-1, left)：插到最后一个元素之前；空则等价于追加
                    if (!tmp.empty()) tmp.insert(tmp.end() - 1, node->left);
                    else tmp.push_back(node->left);
                }
            }
            q = tmp;
        }
        vector<int> out;
        for (auto* p : res) if (p) out.push_back(p->val);  // 过滤掉 None
        return out;
    }
};
