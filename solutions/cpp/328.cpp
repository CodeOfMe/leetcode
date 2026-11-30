// 328. 奇偶链表
#include "common.h"

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    // 处理单链表，将奇数位置节点和偶数位置节点分离，奇数段在前偶数段在后
    ListNode* oddEvenList(ListNode* head) {
        ListNode* root = head;
        int i = 1;
        ListNode* last = nullptr;   // 记录最后一个奇数位置节点
        ListNode* first = nullptr;  // 第一个偶数节点
        if (head && head->next) first = head->next;

        while (head) {
            ListNode* latter = head->next;     // 当前节点的后继节点
            if (i % 2 != 0) last = head;       // 奇数位置节点连接到 last 上
            if (head->next) head->next = head->next->next; // 跳过一个偶数节点
            head = latter;
            i++;
        }
        if (last) last->next = first; // 将奇数段与偶数段相连
        return root;                  // 返回重组后的链表头
    }
};
