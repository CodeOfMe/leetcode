// 61. Rotate List
#include "common.h"

// 向右旋转链表 k 个位置
struct ListNode* rotateRight(struct ListNode* head, int k) {
    if (!head || !head->next || k == 0) return head;
    // 统计长度并取最后一个节点
    int len = 1;
    struct ListNode* last = head;
    while (last->next) { last = last->next; len++; }
    k = k % len;
    if (k == 0) return head;
    // 新尾节点是第 len-k-1 个节点
    struct ListNode* tail = head;
    for (int i = 0; i < len - k - 1; i++) tail = tail->next;
    struct ListNode* start = tail->next;
    tail->next = NULL;
    last->next = head;
    return start;
}
