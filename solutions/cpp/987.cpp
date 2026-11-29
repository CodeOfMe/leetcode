// 987. Vertical Order Traversal of a Binary Tree
#include "common.h"
#include <tuple>
struct TreeNode { int val; TreeNode *left; TreeNode *right; };
class Solution {
public:
    vector<tuple<int, int, int>> arr;  // (x, y, val)

    void dfs(TreeNode* node, int x, int y) {
        if (!node) return;
        arr.emplace_back(x, y, node->val);
        dfs(node->left, x - 1, y + 1);
        dfs(node->right, x + 1, y + 1);
    }

    vector<vector<int>> verticalTraversal(TreeNode* root) {
        dfs(root, 0, 0);
        sort(arr.begin(), arr.end());  // 按 x，再 y，再 val 排序
        vector<vector<int>> res;
        // 按 x 分组
        for (size_t i = 0; i < arr.size();) {
            size_t j = i;
            while (j < arr.size() && get<0>(arr[j]) == get<0>(arr[i])) j++;
            vector<int> g;
            for (size_t k = i; k < j; k++) g.push_back(get<2>(arr[k]));
            res.push_back(g);
            i = j;
        }
        return res;
    }
};
