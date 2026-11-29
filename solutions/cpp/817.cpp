// 817. Components in Linked List
#include "common.h"

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    // 统计链表里“连续在 G 中的节点段”的个数：遇到一段 G 节点算一个连通分量
    int numComponents(ListNode* head, vector<int>& G) {
        unordered_set<int> set_g(G.begin(), G.end());
        int num_connected = 0;
        while (head) {
            if (!set_g.count(head->val)) {
                head = head->next;
                continue;
            }
            while (head && set_g.count(head->val)) head = head->next;
            num_connected += 1;
        }
        return num_connected;
    }
};
