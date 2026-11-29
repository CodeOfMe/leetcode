// 501. Mode in Binary Search Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; };

class Solution {
    // 先序遍历统计频次（保持首次出现顺序），再取频次等于最大频次的所有值。
    vector<int> keys;
    unordered_map<int, int> freq;
    void traverse(TreeNode* node) {
        if (!node) return;
        if (freq.find(node->val) == freq.end()) keys.push_back(node->val);
        freq[node->val]++;
        traverse(node->left);
        traverse(node->right);
    }
public:
    vector<int> findMode(TreeNode* root) {
        keys.clear(); freq.clear();
        traverse(root);
        int mx = 0;
        for (auto& [k, v] : freq) mx = max(mx, v);
        vector<int> res;
        for (int k : keys) if (freq[k] == mx) res.push_back(k);
        return res;
    }
};
