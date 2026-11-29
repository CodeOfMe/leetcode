// 108. Convert Sorted Array to Binary Search Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
    // 取中间索引为根（mid = len/2，向下取整），递归构建左右子树
    TreeNode* build(vector<int>& nums, int lo, int hi) {
        if (lo >= hi) return nullptr;   // 空区间返回 null
        int mid = (lo + hi) / 2;
        TreeNode* root = new TreeNode(nums[mid]);
        root->left = build(nums, lo, mid);
        root->right = build(nums, mid + 1, hi);
        return root;
    }
public:
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        return build(nums, 0, (int)nums.size());
    }
};
