// 508. Find Most Frequent Subtree Sum
#include "common.h"

struct TreeNode { int val; TreeNode* left; TreeNode* right; };

class Solution {
    // 后序遍历计算每个子树和，用哈希表统计频率，返回频率最高的所有子树和
    unordered_map<int,int> dic;
    int mx = 0;

    int traverse(TreeNode* node) {
        if (!node) return 0;
        int sm = traverse(node->left) + traverse(node->right) + node->val;
        mx = max(mx, ++dic[sm]);   // 记录频率并更新最高频次
        return sm;
    }

public:
    vector<int> findFrequentTreeSum(TreeNode* root) {
        if (!root) return {};
        traverse(root);
        vector<int> res;
        for (auto& kv : dic)
            if (kv.second == mx) res.push_back(kv.first);
        return res;
    }
};
