// 1019. Next Greater Node In Linked List
#include "common.h"
struct ListNode { int val; ListNode *next; ListNode(int x) : val(x), next(NULL) {} };

class Solution {
public:
    // 用最小堆（按节点值）找每个节点的下一个更大值，对应 Python heapq 解法。
    vector<int> nextLargerNodes(ListNode* head) {
        // 堆元素：{value, index}，priority_queue 默认大顶堆，取负实现小顶堆
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> heap;
        vector<int> res;
        int j = 0;
        for (ListNode* p = head; p; p = p->next, j++) {
            res.push_back(0);
            while (!heap.empty() && heap.top().first < p->val) {
                int idx = heap.top().second;
                heap.pop();
                res[idx] = p->val;
            }
            heap.push({p->val, j});
        }
        return res;
    }
};
