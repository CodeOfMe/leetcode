// 2. Add Two Numbers
#include "common.h"

// 链表按逆序存数字，逐位相加并处理进位
struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2) {
    int left = 0;                        /* 进位值 */
    struct ListNode dummy = {0, NULL};   /* 哑节点，用于简化返回结果 */
    struct ListNode* cur = &dummy;
    while (l1 || l2 || left) {
        int sm = left;                   /* 计算当前位的和 */
        if (l1) sm += l1->val;
        if (l2) sm += l2->val;
        left = sm / 10;                  /* 进位 */
        cur = cur->next = (struct ListNode*)malloc(sizeof(struct ListNode));
        cur->val = sm % 10;
        cur->next = NULL;
        l1 = l1 ? l1->next : NULL;       /* 移动指针，准备处理下一位 */
        l2 = l2 ? l2->next : NULL;
    }
    return dummy.next;                   /* 返回真正的头节点 */
}
