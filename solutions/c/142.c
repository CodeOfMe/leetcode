// 142. Linked List Cycle II
#include "common.h"

// 快慢指针找相遇点，再让 root 与 slow 同速前进，相遇处即入环点
struct ListNode* detectCycle(struct ListNode* head) {
    struct ListNode *fast = head, *slow = head, *root = head;

    while (fast && fast->next) {
        slow = slow->next;          // 慢指针每次一步
        fast = fast->next->next;    // 快指针每次两步
        if (slow == fast) {         // 相遇说明有环
            while (root != slow) {  // root 与 slow 同速前进直到相遇
                root = root->next;
                slow = slow->next;
            }
            return root;            // 入环点
        }
    }
    return NULL;
}
