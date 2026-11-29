// 143. Reorder List
#include "common.h"

// 把节点按顺序交错排列：1->n->2->n-1->... 原地重排
void reorderList(struct ListNode* head) {
    if (head) {
        // 将链表节点存入数组
        int cap = 1024, n = 0;
        struct ListNode** arr = (struct ListNode**)malloc(sizeof(struct ListNode*) * cap);
        struct ListNode* h = head;
        while (h) {
            if (n == cap) { cap *= 2; arr = (struct ListNode**)realloc(arr, sizeof(struct ListNode*) * cap); }
            arr[n++] = h;
            h = h->next;
        }

        int l = 0, r = n - 1;
        struct ListNode dummy; dummy.next = NULL;   // 哑节点
        struct ListNode* prev = &dummy;
        // 双指针从两端交替插入
        while (l < r) {
            prev->next = arr[l];
            arr[l]->next = arr[r];
            prev = arr[r];
            l++; r--;
        }
        // 处理奇数个节点的情况
        if (l == r) prev->next = arr[l];
        // 断开重排后的末尾，防止成环
        arr[l]->next = NULL;
        free(arr);
    }
}
