// 876. Middle of the Linked List
#include "common.h"

// 先统计节点数量，再移动 root 到中间位置
struct ListNode* middleNode(struct ListNode* head) {
    struct ListNode* root = head;
    int n = 0;
    // 遍历链表统计节点数量
    while (head) {
        head = head->next;
        n++;
    }
    // 移动 root 到链表中间位置
    for (int i = 0; i < n / 2; i++) root = root->next;
    return root;
}
