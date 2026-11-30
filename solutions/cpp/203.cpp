// 203. Remove Linked List Elements
#include "common.h"

struct ListNode { int val; ListNode* next; ListNode(int x) : val(x), next(nullptr) {} };

class Solution {
public:
    // 移除链表中的指定值节点
    ListNode* removeElements(ListNode* head, int val) {
        // 使用虚拟头节点简化边界情况处理
        ListNode dummy(0);        // 虚拟头节点（对应 Python 的 ListNode(None)）
        dummy.next = head;
        ListNode* prev = &dummy;
        ListNode* curr = head;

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
};
