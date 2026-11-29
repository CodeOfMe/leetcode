// 21. Merge Two Sorted Lists
#include "common.h"

// 递归合并：取较小节点，剩余部分继续递归（忠实还原 Python）
struct ListNode* mergeTwoLists(struct ListNode* l1, struct ListNode* l2) {
    if (!l1) return l2;          // 如果 l1 为空，返回 l2
    if (!l2) return l1;          // 如果 l2 为空，返回 l1
    if (l1->val < l2->val) {
        l1->next = mergeTwoLists(l1->next, l2);  // 递归合并剩余部分
        return l1;
    } else {
        l2->next = mergeTwoLists(l1, l2->next);
        return l2;
    }
}
