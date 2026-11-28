// 83. Remove Duplicates from Sorted List
#include "common.h"
struct ListNode { int val; ListNode* next; ListNode():val(0),next(nullptr){} ListNode(int x):val(x),next(nullptr){} };
class Solution {
public:
    // 删除排序链表中重复的元素，每个元素只保留一次
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode* cur = head;   // 当前指针，与 root 同起点
        ListNode* root = head;  // 记录头结点

        while (head) {          // 遍历链表
            if (head->val != cur->val)  // 当前节点值与 cur 不等
                cur = cur->next = head; // 更新 cur 指向并移动到 head 位置
            head = cur->next = head->next; // 移动 head 指针
        }

        return root;            // 返回新的头结点
    }
};
