// 817. Components in Linked List
#include "common.h"

// 统计链表里“连续在 G 中的节点段”的个数：遇到一段 G 节点算一个连通分量
int numComponents(struct ListNode* head, int* G, int GSize) {
    // 用布尔数组做集合（G 中元素范围 0..10000）
    bool set_g[10001];
    for (int i = 0; i <= 10000; i++) set_g[i] = false;
    for (int i = 0; i < GSize; i++) set_g[G[i]] = true;

    int num_connected = 0;
    while (head) {
        if (!set_g[head->val]) {
            head = head->next;
            continue;
        }
        while (head && set_g[head->val]) head = head->next;
        num_connected += 1;
    }
    return num_connected;
}
