// 654. Maximum Binary Tree
#include "common.h"

// 区间 [lo,hi) 中取最大值为根，递归构造左右子树
static struct TreeNode* build(int* nums, int lo, int hi) {
    if (lo >= hi) return NULL;
    int pos = lo;
    for (int i = lo; i < hi; i++)
        if (nums[i] > nums[pos]) pos = i;
    struct TreeNode* root = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    root->val = nums[pos];
    root->left = build(nums, lo, pos);
    root->right = build(nums, pos + 1, hi);
    return root;
}

struct TreeNode* constructMaximumBinaryTree(int* nums, int numsSize) {
    return build(nums, 0, numsSize);
}
