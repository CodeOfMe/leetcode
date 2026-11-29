// 725. Split Linked List in Parts
#include "common.h"

struct ListNode** splitListToParts(struct ListNode* root, int k, int* returnSize) {
    /*
     * 计算链表节点总数并确定每部分的长度和剩余节点数。
     * 返回分割后的链表头节点数组。
     */
    int n = 0;
    struct ListNode* node = root;
    // 计算链表总长度
    while (node) { n++; node = node->next; }

    int count = n / k;      // 每部分的基本长度
    int residual = n % k;   // 剩余节点数，用于分配到前几部分

    int i = 0;
    // 初始化结果数组，大小为 k，全部置空
    struct ListNode** ret = (struct ListNode**)malloc(sizeof(struct ListNode*) * k);
    for (int t = 0; t < k; t++) ret[t] = NULL;
    *returnSize = k;

    struct ListNode* prev = root;
    int kk = k;
    while (prev && kk > 0) {
        node = prev;        // 当前部分的起始节点
        int leftover = count;  // 每个部分的基本长度计数器

        ret[i] = node;      // 当前部分头节点
        i++;

        while (node && leftover > 1) {  // 遍历到基本长度减一
            node = node->next;
            leftover--;
        }

        if (node && count != 0 && residual) {
            // 还有剩余节点且当前部分还未满，则继续分配一个节点
            node = node->next;
            residual--;
        }

        struct ListNode* nxt = node ? node->next : NULL;  // 下一部分起始
        if (node) node->next = NULL;  // 断开当前部分与后续链表的连接
        prev = nxt;

        kk--;  // 减少剩余部分数量
    }

    return ret;
}
