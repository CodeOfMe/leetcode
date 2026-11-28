// 86. Partition List
#include "common.h"

// 分区链表：所有小于 x 的节点排在大于等于 x 的节点之前，保持各自相对顺序
struct ListNode* partition(struct ListNode* head, int x) {
    // 两个虚拟头节点，分别串接小于 x 与大于等于 x 的节点
    struct ListNode lessHead; lessHead.val = -1; lessHead.next = NULL;
    struct ListNode greatHead; greatHead.val = -1; greatHead.next = NULL;
    struct ListNode* less = &lessHead;
    struct ListNode* great = &greatHead;

    while (head) {
        if (head->val < x) {
            less = less->next = head;
        } else {
            great = great->next = head;
        }
        head = head->next;
    }

    less->next = greatHead.next; // 连接两个链表
    great->next = NULL;

    return lessHead.next;        // 返回新的头节点
}
