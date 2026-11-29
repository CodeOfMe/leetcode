// 109. Convert Sorted List to Binary Search Tree
#include "common.h"

// 递归地从数组 [l,r] 区间构造平衡 BST，取中间为中点
static struct TreeNode* build(int* arr, int l, int r) {
    if (l > r) return NULL;                    // 区间为空则返回空节点
    int mid = (l + r) / 2;
    struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    node->val = arr[mid];
    node->left = build(arr, l, mid - 1);       // 左半部分建左子树
    node->right = build(arr, mid + 1, r);      // 右半部分建右子树
    return node;
}

// 将有序链表转换为二叉搜索树
struct TreeNode* sortedListToBST(struct ListNode* head) {
    // 先把链表节点值存入数组
    int n = 0;
    struct ListNode* p = head;
    while (p) { n++; p = p->next; }
    int* arr = (int*)malloc(sizeof(int) * (n > 0 ? n : 1));
    p = head;
    for (int i = 0; i < n; i++) { arr[i] = p->val; p = p->next; }
    struct TreeNode* root = build(arr, 0, n - 1);
    free(arr);
    return root;
}
