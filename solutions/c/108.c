// 108. Convert Sorted Array to Binary Search Tree
#include "common.h"

// 取中间索引为根（mid = len/2，向下取整），递归构建左右子树。
static struct TreeNode* build(int* nums, int lo, int hi) {
    if (lo >= hi) return NULL;   // 空区间返回 NULL
    int mid = (lo + hi) / 2;
    struct TreeNode* root = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    root->val = nums[mid]; root->left = NULL; root->right = NULL;
    root->left = build(nums, lo, mid);
    root->right = build(nums, mid + 1, hi);
    return root;
}

struct TreeNode* sortedArrayToBST(int* nums, int numsSize) {
    return build(nums, 0, numsSize);
}
