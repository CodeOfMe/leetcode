// 19. Remove Nth Node From End of List
#include "common.h"
struct ListNode { int val; ListNode* next; ListNode(int v = 0):val(v),next(nullptr){} };
class Solution {
public:
    // 哑结点 + 节点数组，定位倒数第 n 个节点的前驱后跳过它
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode dummy(0);
        dummy.next = head;
        vector<ListNode*> arr = {&dummy};
        ListNode* cur = head;
        while (cur) { arr.push_back(cur); cur = cur->next; }
        // 倒数第 n 个节点的前驱是 arr[size - n - 1]
        ListNode* pre = arr[arr.size() - n - 1];
        pre->next = pre->next->next;
        return dummy.next;
    }
};
