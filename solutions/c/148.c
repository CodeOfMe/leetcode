// 148. Sort List
#include "common.h"

static int cmpint(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

struct ListNode* sortList(struct ListNode* head) {
    // 将链表中的数值提取到数组中并排序
    int len = 0;
    struct ListNode* t = head;
    while (t) { len++; t = t->next; }
    if (len == 0) return NULL;

    int* ls = malloc(sizeof(int) * len);
    int i = 0;
    for (t = head; t; t = t->next) ls[i++] = t->val;
    qsort(ls, len, sizeof(int), cmpint);

    // 遍历排序后的数组，并构建新的有序链表
    struct ListNode* root = head = malloc(sizeof(struct ListNode));
    head->val = ls[0]; head->next = NULL;
    for (i = 1; i < len; i++) {
        head->next = malloc(sizeof(struct ListNode));
        head = head->next;
        head->val = ls[i];
        head->next = NULL;
    }
    free(ls);
    return root;
}
