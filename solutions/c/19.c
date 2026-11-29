// 19. Remove Nth Node From End of List
#include "common.h"

struct ListNode* removeNthFromEnd(struct ListNode* head, int n) {
    // 创建哑结点，方便操作
    struct ListNode dummy;
    dummy.val = 0; dummy.next = head;
    // 把哑结点和链表所有节点指针存进数组 arr
    struct ListNode** arr = (struct ListNode**)malloc(sizeof(struct ListNode*) * 32);
    int cnt = 0;
    arr[cnt++] = &dummy;
    struct ListNode* cur = head;
    while (cur) { arr[cnt++] = cur; cur = cur->next; }
    // 倒数第 n 个节点的前驱是 arr[cnt - n - 1]
    struct ListNode* pre = arr[cnt - n - 1];
    pre->next = pre->next->next;
    free(arr);
    return dummy.next;
}
