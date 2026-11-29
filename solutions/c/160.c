// 160. Intersection of Two Linked Lists
#include "common.h"

struct ListNode* getIntersectionNode(struct ListNode *headA, struct ListNode *headB) {
    struct ListNode *r1 = headA, *r2 = headB;
    int l1 = 0, l2 = 0;
    // 先分别求两条链表的长度
    while (headA) { headA = headA->next; l1++; }
    while (headB) { headB = headB->next; l2++; }
    // 让长链表先走长度差，使两者到交点距离相等
    while (l1 > l2) { r1 = r1->next; l1--; }
    while (l2 > l1) { r2 = r2->next; l2--; }
    // 同步前进，相遇点即交点（不相交则同为 NULL）
    while (r1 != r2) { r1 = r1->next; r2 = r2->next; }
    return r1;
}
