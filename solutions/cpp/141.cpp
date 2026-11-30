// 141. Linked List Cycle
#include "common.h"

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    // 判断链表中是否存在环：快慢指针，慢走一步、快走两步，相遇则有环
    bool hasCycle(ListNode* head) {
        // 慢指针从头开始，快指针从第二个节点开始（若为空则为 nullptr）
        ListNode* slow = head;
        ListNode* fast = head ? head->next : nullptr;

        while (slow != nullptr && fast != nullptr) {
            if (slow == fast) return true;  // 快慢相遇，存在环
            slow = slow->next;
            fast = fast->next ? fast->next->next : nullptr;
        }
        // 结束循环后未发现快慢相遇，说明无环
        return false;
    }
};
