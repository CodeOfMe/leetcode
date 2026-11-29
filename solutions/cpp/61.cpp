// 61. Rotate List
#include "common.h"
struct ListNode { int val; ListNode* next; ListNode() : val(0), next(nullptr) {} };
class Solution {
public:
    ListNode* rotateRight(ListNode* head, int k) {
        // 求长度，成环后在断点处断开
        if (!head || !head->next || k == 0) return head;
        int len = 1;
        ListNode* last = head;
        while (last->next) { last = last->next; len++; }
        k %= len;
        if (k == 0) return head;
        ListNode* tail = head;
        for (int i = 0; i < len - k - 1; i++) tail = tail->next;
        ListNode* start = tail->next;
        tail->next = nullptr;
        last->next = head;
        return start;
    }
};
