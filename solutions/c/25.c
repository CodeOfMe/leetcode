// 25. Reverse Nodes in k-Group
#include "common.h"

// 反转每 k 个节点的链表组，不足 k 个的尾部保持原序
struct ListNode* reverseKGroup(struct ListNode* head, int k) {
    struct ListNode dummy; dummy.val = 0; dummy.next = NULL; // 虚拟头结点
    struct ListNode* last = &dummy;                          // last 指针
    struct ListNode* cur = head;                             // 当前处理的起始节点

    while (cur) {
        struct ListNode* first = cur;                        // 记录当前起始节点
        int cnt = 1;                                         // 计数器置为 1

        // 检查剩余是否达到 k 个节点
        while (cnt < k && cur) { cur = cur->next; cnt++; }

        if (cnt == k && cur) {                               // 正好有 k 个节点
            cur = first;
            struct ListNode* prev = NULL;                    // 初始化 prev 为 NULL
            for (int _ = 0; _ < k; _++) {                    // 反转 k 个节点
                struct ListNode* next_node = cur->next;      // 保存当前节点的下一个节点
                cur->next = prev;
                prev = cur;
                cur = next_node;
            }
            last->next = prev;                               // 更新 last 和链表结构
            last = first;
        } else {
            last->next = first;                              // 不足 k 个节点，直接连接
        }
    }
    return dummy.next;                                       // 返回新的头结点
}
