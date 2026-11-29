// 23. Merge k Sorted Lists
#include "common.h"

// 收集所有链表节点到一个数组，按 val 排序后重新串接成一条新链表
static int cmp_node(const void* a, const void* b) {
    struct ListNode* x = *(struct ListNode**)a;
    struct ListNode* y = *(struct ListNode**)b;
    return x->val - y->val;
}

struct ListNode* mergeKLists(struct ListNode** lists, int listsSize) {
    int cap = 0;
    for (int i = 0; i < listsSize; i++)
        for (struct ListNode* li = lists[i]; li; li = li->next) cap++;
    if (cap == 0) return NULL;

    struct ListNode** nodes = (struct ListNode**)malloc(sizeof(struct ListNode*) * cap);
    int idx = 0;
    for (int i = 0; i < listsSize; i++)
        for (struct ListNode* li = lists[i]; li; li = li->next) nodes[idx++] = li;

    // 按节点的 val 值从小到大排序，依次构建新链表
    qsort(nodes, cap, sizeof(struct ListNode*), cmp_node);
    for (int i = 0; i < cap - 1; i++) nodes[i]->next = nodes[i + 1];
    nodes[cap - 1]->next = NULL;

    struct ListNode* head = nodes[0];
    free(nodes);
    return head; // 返回合并后的链表头部
}
