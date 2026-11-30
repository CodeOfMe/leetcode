// 142. Linked List Cycle II
#include "common.h"

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    // 检测链表是否存在环并找到入环点
    ListNode* detectCycle(ListNode* head) {
        // 快慢指针和根节点指针都指向头节点
        ListNode *fast = head, *slow = head, *root = head;

        // 使用快慢指针法查找相遇点
        while (fast && fast->next) {
            slow = slow->next;          // 慢指针每次移动一步
            fast = fast->next->next;    // 快指针每次移动两步
            if (slow == fast) {         // 快慢相遇说明存在环
                // 重新定位根节点到头节点，root 与 slow 同速前进直到相遇
                while (root != slow) {
                    root = root->next;
                    slow = slow->next;
                }
                return root;            // 入环点
            }
        }
        return nullptr;  // 没有环
    }
};
