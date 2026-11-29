// 141. Linked List Cycle
#include "common.h"

// 快慢指针：慢走一步、快走两步，相遇则有环
bool hasCycle(struct ListNode* head) {
    struct ListNode* slow = head;
    struct ListNode* fast = head ? head->next : NULL;

    while (slow != NULL && fast != NULL) {
        if (slow == fast) return true;   // 快慢相遇，存在环
        slow = slow->next;
        fast = fast->next ? fast->next->next : NULL;
    }
    return false;
}
