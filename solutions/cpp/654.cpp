// 654. Maximum Binary Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
    // 区间 [lo,hi) 中取最大值为根，递归构造左右子树
    TreeNode* build(vector<int>& nums, int lo, int hi) {
        if (lo >= hi) return NULL;
        int pos = lo;
        for (int i = lo; i < hi; i++)
            if (nums[i] > nums[pos]) pos = i;
        TreeNode* root = new TreeNode(nums[pos]);
        root->left = build(nums, lo, pos);
        root->right = build(nums, pos + 1, hi);
        return root;
    }
public:
    TreeNode* constructMaximumBinaryTree(vector<int>& nums) {
        return build(nums, 0, (int)nums.size());
    }
};
