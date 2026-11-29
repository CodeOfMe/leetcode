// 1046. Last Stone Weight
#include "common.h"

class Solution {
public:
    // 用最大堆模拟不断取两最重石块相减；Python 里排序+插入等价于最大堆。
    int lastStoneWeight(vector<int>& stones) {
        priority_queue<int> pq(stones.begin(), stones.end());
        while (pq.size() > 1) {
            int a = pq.top(); pq.pop();
            int b = pq.top(); pq.pop();
            pq.push(a - b); // a>=b，差值即 bisect.insort 的插入值
        }
        return pq.empty() ? 0 : pq.top();
    }
};
