// 82. Remove Duplicates from Sorted List II
#include "common.h"
struct ListNode { int val; ListNode* next; ListNode():val(0),next(nullptr){} ListNode(int x):val(x),next(nullptr){} };
class Solution {
public:
    // 删除链表中所有出现重复的元素，返回不含重复值节点的新链表头结点
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode dummy(0);          // 哑节点
        dummy.next = head;          // 哑节点指向原链表头结点

        ListNode* prev = nullptr;       // 前一个节点
        ListNode* prev_num = &dummy;    // 前一个节点的前驱节点

        while (head) {              // 遍历整个链表
            if (prev && prev->val != head->val)
                prev_num = prev;    // 更新前驱节点

            if (prev && prev->val == head->val) {
                while (head && head->next && head->next->val == head->val)
                    head = head->next; // 跳过重复节点
                head = head->next;
                prev_num->next = head; // 调整指针，跳过重复节点
            }

            prev = head;            // 更新前一个节点
            if (head)
                head = head->next;  // 向后移动当前节点
        }

        return dummy.next;          // 返回新链表的头结点
    }
};
