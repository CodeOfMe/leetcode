// 23. Merge k Sorted Lists
#include "common.h"
struct ListNode { int val; ListNode* next; ListNode():val(0),next(nullptr){} };
class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        // 收集所有节点，按 val 排序后重新串接成新链表
        vector<ListNode*> nodes;
        for (auto li : lists)
            for (auto p = li; p; p = p->next) nodes.push_back(p);
        sort(nodes.begin(), nodes.end(), [](ListNode* a, ListNode* b) { return a->val < b->val; });
        for (int i = 0; i + 1 < (int)nodes.size(); i++) nodes[i]->next = nodes[i + 1];
        if (!nodes.empty()) nodes.back()->next = nullptr;
        return nodes.empty() ? nullptr : nodes[0]; // 返回合并后的链表头部
    }
};
