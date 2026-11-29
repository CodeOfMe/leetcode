// 109. Convert Sorted List to Binary Search Tree
#include "common.h"
struct ListNode { int val; ListNode *next; ListNode(int x) : val(x), next(NULL) {} };
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
    // 递归从数组下标区间构造平衡 BST，取中点为根
    TreeNode* build(vector<int>& arr, int l, int r) {
        if (l > r) return nullptr;
        int mid = (l + r) / 2;
        TreeNode* node = new TreeNode(arr[mid]);
        node->left = build(arr, l, mid - 1);
        node->right = build(arr, mid + 1, r);
        return node;
    }
public:
    // 将有序链表转换为二叉搜索树
    TreeNode* sortedListToBST(ListNode* head) {
        vector<int> arr;                     // 先把链表值存入数组
        for (ListNode* p = head; p; p = p->next) arr.push_back(p->val);
        return build(arr, 0, (int)arr.size() - 1);
    }
};
