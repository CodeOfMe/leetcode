// 199. Binary Tree Right Side View
#include "common.h"
struct TreeNode { int val; TreeNode* left; TreeNode* right; TreeNode():val(0),left(nullptr),right(nullptr){} };

// 右视图：逐层 BFS，每层取最后一个非空节点的值
class Solution {
public:
    vector<int> rightSideView(TreeNode* root) {
        vector<int> res;
        vector<TreeNode*> q{root};
        auto anyNonNull = [](const vector<TreeNode*>& v) {
            for (auto* p : v) if (p) return true;
            return false;
        };
        while (anyNonNull(q)) {
            res.push_back(q.back()->val);  // 当前层最右节点
            vector<TreeNode*> nq;
            for (auto* node : q) {
                if (!node) continue;
                if (node->left) nq.push_back(node->left);
                if (node->right) nq.push_back(node->right);
            }
            q = nq;
        }
        return res;
    }
};
