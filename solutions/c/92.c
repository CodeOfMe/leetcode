// 92. Reverse Linked List II
#include "common.h"

// 反转链表中第 m 到第 n 个节点（1-indexed），返回新的头结点
struct ListNode* reverseBetween(struct ListNode* head, int m, int n) {
    // 虚拟头节点，方便处理边界情况
    struct ListNode dummy;
    dummy.val = 0;
    dummy.next = head;

    struct ListNode* prev = &dummy;
    int i = 1;
    // 反转用到的四个指针
    struct ListNode *head_left = NULL, *head_right = NULL, *left = NULL, *right = NULL;

    // m == n 时无需反转
    if (m == n) return dummy.next;

    // 头插法：把 (m, n] 区间的节点逐个摘下来插到区间头节点之前
    while (i < m) { prev = prev->next; i++; }
    head_left = prev;          // 区间的前驱
    right = prev->next;        // 区间头节点，反转后变为区间尾节点
    left = prev->next;         // 当前工作节点

    while (i < n) {            // 每次把 left 的下一个节点摘下来头插
        struct ListNode* nxt = left->next;
        left->next = nxt->next;
        nxt->next = head_left->next;
        head_left->next = nxt;
        i++;
    }
    head_right = left->next;   // 反转结束后的下一节点
    (void)head_right;

    return dummy.next;
}
