// 143. Reorder List
#include "common.h"

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    // 重新排序链表，将节点按顺序交错排列：1->n->2->n-1->...
    void reorderList(ListNode* head) {
        if (head) {
            // 将链表节点存入数组
            vector<ListNode*> arr;
            while (head) {
                arr.push_back(head);
                head = head->next;
            }

            int l = 0, r = (int)arr.size() - 1;
            ListNode dummy(0);
            ListNode* prev = &dummy;
            // 双指针从两端交替插入
            while (l < r) {
                prev->next = arr[l];
                arr[l]->next = arr[r];
                prev = arr[r];
                l++; r--;
            }
            // 处理奇数个节点的情况
            if (l == r) prev->next = arr[l];
            // 断开重排后的末尾，防止形成环
            arr[l]->next = nullptr;
        }
    }
};
