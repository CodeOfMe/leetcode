// 2. Add Two Numbers
#include "common.h"
struct ListNode { int val; ListNode* next; ListNode():val(0),next(nullptr){} };
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        int left = 0;                 // 进位值
        ListNode dummy;               // 哑节点，用于简化返回结果
        dummy.val = -1;
        ListNode* cur = &dummy;
        while (l1 || l2 || left) {
            int sm = left;            // 计算当前位的和
            if (l1) sm += l1->val;
            if (l2) sm += l2->val;
            left = sm / 10;           // 进位
            cur = cur->next = new ListNode();
            cur->val = sm % 10;
            l1 = l1 ? l1->next : nullptr;   // 移动指针，准备处理下一位
            l2 = l2 ? l2->next : nullptr;
        }
        return dummy.next;            // 返回真正的头节点
    }
};
