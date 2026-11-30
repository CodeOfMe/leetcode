// 206. Reverse Linked List
#include "common.h"

// 递归反转，pre 记录反转时的前驱节点
static struct ListNode* reverseHelper(struct ListNode* head, struct ListNode* pre) {
    if (head) {
        struct ListNode* nex = head->next; // 记录下一个节点
        head->next = pre;                  // 修改当前节点指向前驱节点
        return nex ? reverseHelper(nex, head) : head; // 递归反转剩余链表
    }
    return pre;
}

struct ListNode* reverseList(struct ListNode* head) {
    return reverseHelper(head, NULL);
}
