// 147. Insertion Sort List
#include "common.h"

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    // 使用插入排序对链表进行排序
    ListNode* insertionSortList(ListNode* head) {
        ListNode ref(INT_MIN);  // 哨兵头节点
        ref.next = head;
        int n = 0;

        while (head) {
            // 创建新节点并初始化
            ListNode* inserted = new ListNode(head->val);
            ListNode* curr = ref.next;
            ListNode* prev = &ref;
            n++;

            // 遍历已排序部分，找到插入位置
            for (int i = 0; i < n - 1; i++) {
                if (inserted->val < curr->val) {
                    prev->next = inserted;
                    inserted->next = curr;
                    // 如果是最后一个位置，则断开链表
                    if (i >= n - 2) curr->next = nullptr;
                    break;
                } else {
                    prev = curr;
                    curr = curr->next;
                }
            }
            // 移动未排序部分的头指针
            head = head->next;
        }
        return ref.next;
    }
};
