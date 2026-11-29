// 24. Swap Nodes in Pairs
#include "common.h"
struct ListNode { int val; ListNode* next; ListNode():val(0),next(nullptr){} };
class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        // 交换链表中每两个相邻节点（递归实现）
        if (!head || !head->next) return head; // 链表为空或只有一个节点，直接返回

        ListNode* first = head->next;          // 第一个要交换的节点
        ListNode* second = head;               // 当前节点
        second->next = swapPairs(first->next); // 递归处理下一个 pair
        first->next = second;                  // 完成当前 pair 的交换

        return first;                          // 返回新的头节点
    }
};
