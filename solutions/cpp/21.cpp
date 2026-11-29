// 21. Merge Two Sorted Lists
#include "common.h"
struct ListNode { int val; ListNode* next; ListNode(int v = 0):val(v),next(nullptr){} };
class Solution {
public:
    // 递归合并：取较小节点，剩余部分继续递归
    ListNode* mergeTwoLists(ListNode* l1, ListNode* l2) {
        if (!l1) return l2;
        if (!l2) return l1;
        if (l1->val < l2->val) {
            l1->next = mergeTwoLists(l1->next, l2);  // 递归合并剩余部分
            return l1;
        } else {
            l2->next = mergeTwoLists(l1, l2->next);
            return l2;
        }
    }
};
