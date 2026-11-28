// 83. Remove Duplicates from Sorted List
#include "common.h"

// 删除排序链表中重复的元素，每个元素只保留一次
struct ListNode* deleteDuplicates(struct ListNode* head) {
    struct ListNode* cur = head;    // 当前指针，与 root 同起点
    struct ListNode* root = head;   // 记录头结点

    while (head) {                  // 遍历链表
        if (head->val != cur->val)  // 当前节点值与 cur 不等
            cur = cur->next = head; // 更新 cur 指向并移动到 head 位置
        head = cur->next = head->next; // 移动 head 指针
    }

    return root;                    // 返回新的头结点
}
