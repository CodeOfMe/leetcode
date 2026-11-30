// 237. Delete Node in a Linked List
#include "common.h"

struct ListNode { int val; ListNode* next; ListNode(int x) : val(x), next(nullptr) {} };

class Solution {
public:
    // 删除链表中的节点：把当前节点的值设为下一节点的值，然后跳过下一节点，
    // 相当于移除了下一节点（无法访问前驱节点时的经典做法）。
    void deleteNode(ListNode* node) {
        node->val = node->next->val;     // 将当前节点值设为下一节点值
        node->next = node->next->next;   // 跳过下一节点，直接指向后继节点
    }
};
