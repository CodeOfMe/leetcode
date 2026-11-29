// 92. Reverse Linked List II
#include "common.h"
struct ListNode { int val; ListNode* next; ListNode():val(0),next(nullptr){} ListNode(int x):val(x),next(nullptr){} };
class Solution {
public:
    // 反转链表中第 m 到第 n 个节点（1-indexed），返回新的头结点
    ListNode* reverseBetween(ListNode* head, int m, int n) {
        ListNode dummy(0);
        dummy.next = head;      // 虚拟头节点，方便处理边界情况

        if (m == n) return dummy.next; // 区间相同，无需反转

        // 走到区间的前驱节点
        ListNode* head_left = &dummy;
        for (int i = 1; i < m; i++) head_left = head_left->next;

        // 区间头节点，反转后它会变成区间尾节点
        ListNode* right = head_left->next;

        // 头插法：把区间尾节点之后的节点逐个摘下来，插到区间头节点之前
        for (int i = m; i < n; i++) {
            ListNode* nxt = right->next;
            right->next = nxt->next;
            nxt->next = head_left->next;
            head_left->next = nxt;
        }

        return dummy.next;
    }
};
