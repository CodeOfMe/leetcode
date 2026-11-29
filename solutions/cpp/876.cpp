// 876. Middle of the Linked List
#include "common.h"

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    // 先统计节点数量，再移动 root 到中间位置
    ListNode* middleNode(ListNode* head) {
        ListNode* root = head;
        int n = 0;
        while (head) { head = head->next; n++; }
        for (int i = 0; i < n / 2; i++) root = root->next;
        return root;
    }
};
