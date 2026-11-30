// 445. Add Two Numbers II
#include "common.h"

// 用数组当栈把链表顺序反转后从低位相加，复用 l1 的节点写回结果（忠实还原 Python）
struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2) {
    int cap1 = 128, cap2 = 128, cap3 = 160;
    int *s1 = (int*)malloc(sizeof(int) * cap1);
    int *s2 = (int*)malloc(sizeof(int) * cap2);
    int *s3 = (int*)malloc(sizeof(int) * cap3);
    int n1 = 0, n2 = 0, n3 = 0;
    struct ListNode* p;

    for (p = l1; p; p = p->next) {
        if (n1 == cap1) { cap1 *= 2; s1 = (int*)realloc(s1, sizeof(int) * cap1); }
        s1[n1++] = p->val;
    }
    for (p = l2; p; p = p->next) {
        if (n2 == cap2) { cap2 *= 2; s2 = (int*)realloc(s2, sizeof(int) * cap2); }
        s2[n2++] = p->val;
    }

    // 确保 s1 不短于 s2，方便进位处理
    if (n1 < n2) {
        int* ts = s1; s1 = s2; s2 = ts;
        int t = n1; n1 = n2; n2 = t;
        struct ListNode* tl = l1; l1 = l2; l2 = tl;
    }

    int residual = 0; // 进位
    for (int i = 0; i < n1; i++) {
        int temp = s1[n1 - 1 - i] + residual;     // 从栈顶弹出
        if (i < n2) temp += s2[n2 - 1 - i];
        if (n3 == cap3) { cap3 *= 2; s3 = (int*)realloc(s3, sizeof(int) * cap3); }
        s3[n3++] = temp % 10;
        residual = temp / 10;
    }
    free(s1); free(s2);

    // 复用 l1 的节点：dummy(1) -> l1 链，逐个写回结果值
    struct ListNode* head = (struct ListNode*)malloc(sizeof(struct ListNode));
    head->val = 1; head->next = l1;
    struct ListNode* q = l1;
    for (int i = 0; i < n3; i++) { q->val = s3[n3 - 1 - i]; q = q->next; }
    free(s3);

    return residual == 1 ? head : head->next; // 有进位则返回 dummy 作为首位
}
