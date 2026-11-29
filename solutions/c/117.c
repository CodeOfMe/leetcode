// 117. Populating Next Right Pointers in Each Node II
#include "common.h"

// 节点带 next，common.h 未定义，自行给出最小定义
struct Node { int val; struct Node *left; struct Node *right; struct Node *next; };

// 用虚拟头结点串起下一层，逐层用 next 指针横向推进，O(1) 额外空间
struct Node* connect(struct Node* root) {
    struct Node dummy;                 // 虚拟头结点，简化链表拼接
    dummy.next = NULL;
    struct Node* tmp;                  // 下一层链表的尾部游标
    struct Node* res = root;           // 保存原始根
    while (root) {
        tmp = &dummy;
        // 遍历当前层的所有节点
        while (root) {
            if (root->left) { tmp->next = root->left; tmp = tmp->next; }
            if (root->right) { tmp->next = root->right; tmp = tmp->next; }
            root = root->next;
        }
        root = dummy.next;             // 进入下一层首节点
        dummy.next = NULL;             // 清空，准备下一轮拼接
    }
    return res;
}
