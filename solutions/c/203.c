// 203. Remove Linked List Elements
#include "common.h"

// 移除链表中的指定值节点
struct ListNode* removeElements(struct ListNode* head, int val) {
    // 使用虚拟头节点简化边界情况处理
    struct ListNode dummy;       // 虚拟头节点（对应 Python 的 ListNode(None)）
    dummy.val = 0;
    dummy.next = head;
    struct ListNode* prev = &dummy;
    struct ListNode* curr = head;

    while (curr) {
        if (curr->val == val) {
            // 当前节点值等于目标值，跳过当前节点
            if (curr == head) {
                head = head->next;
            } else {
                prev->next = curr->next;
            }
        } else {
            // 当前节点值不等于目标值，移动指针到下一个节点
            prev = curr;
        }
        curr = curr->next;
    }

    return head;
}
