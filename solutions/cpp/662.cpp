// 662. Maximum Width of Binary Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
public:
    // 广度优先逐层遍历，按堆下标给节点编号（左=2*i-1，右=2*i）。
    // 每层宽度 = 最右编号 - 最左编号 + 1，取最大。
    int widthOfBinaryTree(TreeNode* root) {
        if (!root) return 0;
        queue<pair<TreeNode*, long long>> q;
        q.push({root, 1});
        long long res = 0;
        while (!q.empty()) {
            int sz = (int)q.size();
            long long mn = q.front().second;
            long long mx = mn;
            for (int i = 0; i < sz; i++) {
                auto [node, pos] = q.front();
                q.pop();
                mx = pos;
                if (node->left) q.push({node->left, pos * 2 - 1});
                if (node->right) q.push({node->right, pos * 2});
            }
            res = max(res, mx - mn + 1);
        }
        return (int)res;
    }
};
