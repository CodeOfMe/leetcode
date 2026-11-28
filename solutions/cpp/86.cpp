// 86. Partition List
#include "common.h"
struct ListNode { int val; ListNode* next; ListNode():val(0),next(nullptr){} ListNode(int x):val(x),next(nullptr){} };
class Solution {
public:
    // 分区链表：所有小于 x 的节点排在大于等于 x 的节点之前，保持各自相对顺序
    ListNode* partition(ListNode* head, int x) {
        // 两个虚拟头节点，分别串接小于 x 与大于等于 x 的节点
        ListNode lessHead(-1), greatHead(-1);
        ListNode* less = &lessHead;
        ListNode* great = &greatHead;

        while (head) {
            if (head->val < x) {
                less = less->next = head;
            } else {
                great = great->next = head;
            }
            head = head->next;
        }

        less->next = greatHead.next; // 连接两个链表
        great->next = nullptr;

        return lessHead.next;        // 返回新的头节点
    }
};
