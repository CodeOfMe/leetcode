// 237. Delete Node in a Linked List
#include "common.h"

// 把后继的值上移并跳过后继，等价于删除给定节点
void deleteNode(struct ListNode* node) {
    node->val = node->next->val;   // 当前节点值设为下一节点值
    node->next = node->next->next; // 跳过下一节点
}
