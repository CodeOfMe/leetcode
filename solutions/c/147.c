// 147. Insertion Sort List
#include "common.h"

// 使用插入排序对链表进行排序
struct ListNode* insertionSortList(struct ListNode* head) {
    // ref 为哨兵，其值不参与比较
    struct ListNode* ref = malloc(sizeof(struct ListNode));
    ref->val = INT_MIN;
    ref->next = head;
    int n = 0;

    while (head) {
        // 创建新的节点并初始化
        struct ListNode* inserted = malloc(sizeof(struct ListNode));
        inserted->val = head->val;
        struct ListNode* curr = ref->next;
        struct ListNode* prev = ref;
        n += 1;

        // 遍历已排序部分，找到插入位置
        for (int i = 0; i < n - 1; i++) {
            if (inserted->val < curr->val) {
                prev->next = inserted;
                inserted->next = curr;
                // 如果是最后一个节点，则断开链表
                if (i >= n - 2) curr->next = NULL;
                break;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }
        // 移动未排序部分的头指针
        head = head->next;
    }
    return ref->next;
}
