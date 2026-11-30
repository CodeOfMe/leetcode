// 445. Add Two Numbers II
#include "common.h"
struct ListNode { int val; ListNode *next; ListNode(int x) : val(x), next(NULL) {} };

class Solution {
public:
    // 用栈反转顺序后从低位相加，复用 l1 节点写回结果（忠实还原 Python）
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        vector<int> s1, s2, s3;
        for (ListNode* p = l1; p; p = p->next) s1.push_back(p->val);
        for (ListNode* p = l2; p; p = p->next) s2.push_back(p->val);

        if (s1.size() < s2.size()) { swap(s1, s2); swap(l1, l2); } // 保证 s1 不短于 s2

        int residual = 0; // 进位
        while (!s1.empty()) {
            int temp = s1.back() + residual; s1.pop_back();
            if (!s2.empty()) { temp += s2.back(); s2.pop_back(); }
            s3.push_back(temp % 10);
            residual = temp / 10;
        }

        ListNode* head = new ListNode(1); head->next = l1;
        ListNode* p = l1;
        while (!s3.empty()) { p->val = s3.back(); s3.pop_back(); p = p->next; }
        return residual == 1 ? head : head->next;
    }
};
