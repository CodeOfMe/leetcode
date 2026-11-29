// 725. Split Linked List in Parts
#include "common.h"
// LeetCode 链表节点的最小定义
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
    // 计算链表节点总数并确定每部分的长度与剩余节点数
    vector<ListNode*> splitListToParts(ListNode* root, int k) {
        int n = 0;
        ListNode* node = root;
        while (node) {  // 计算链表总长度
            n += 1;
            node = node->next;
        }
        int count = n / k;   // 每部分的基本长度
        int residual = n % k;  // 剩余节点数，分配到前几部分

        int i = 0;
        vector<ListNode*> ret(k, nullptr);  // 初始化结果列表，大小为 k
        ListNode* prev = root;
        while (prev && k > 0) {
            ListNode* node = prev;   // 当前部分的起始节点
            int leftover = count;    // 基本长度计数器
            ret[i] = node;           // 当前部分头节点
            i += 1;
            while (node && leftover > 1) {  // 遍历当前部分到基本长度减一
                node = node->next;
                leftover -= 1;
            }
            if (node && count != 0 && residual) {
                // 还有剩余节点且当前部分未满，则再分配一个节点
                node = node->next;
                residual -= 1;
            }
            ListNode* nxt = node ? node->next : nullptr;  // 下一部分起点
            if (node) node->next = nullptr;  // 断开当前部分与后续链表
            prev = nxt;
            k -= 1;  // 减少剩余部分数量
        }
        return ret;
    }
};
