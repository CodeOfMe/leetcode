// 160. Intersection of Two Linked Lists
#include "common.h"

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    // 先求两链表长度，长链先走差值步，再同步前进直到相遇
    ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
        ListNode *r1 = headA, *r2 = headB;
        int l1 = 0, l2 = 0;
        while (headA) { headA = headA->next; l1++; }
        while (headB) { headB = headB->next; l2++; }
        while (l1 > l2) { r1 = r1->next; l1--; }
        while (l2 > l1) { r2 = r2->next; l2--; }
        while (r1 != r2) { r1 = r1->next; r2 = r2->next; }
        return r1;
    }
};
