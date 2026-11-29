// 148. Sort List
#include "common.h"

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode* sortList(ListNode* head) {
        // 将链表中的数值提取到列表中并排序
        vector<int> ls;
        while (head) {
            ls.push_back(head->val);
            head = head->next;
        }
        sort(ls.begin(), ls.end());

        // 列表为空则返回空链表
        if (ls.empty()) return nullptr;

        ListNode* root = head = new ListNode(ls[0]);
        for (int i = 1; i < (int)ls.size(); i++) {
            head->next = new ListNode(ls[i]);
            head = head->next;
        }
        return root;
    }
};
