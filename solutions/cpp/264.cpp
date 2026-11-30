// 264. Ugly Number II
#include "common.h"
class Solution {
public:
    // 用最小堆 + 去重集合逐个生成丑数，返回第 n 个（忠实还原 Python 的堆解法）
    int nthUglyNumber(int n) {
        priority_queue<long long, vector<long long>, greater<long long>> heap;
        unordered_set<long long> used;
        vector<long long> arr;
        heap.push(1);
        used.insert(1);
        for (int i = 0; i < n; i++) {
            long long num = heap.top();
            heap.pop();
            arr.push_back(num);
            for (long long p : {2LL, 3LL, 5LL}) {
                if (!used.count(p * num)) {
                    heap.push(p * num);
                    used.insert(p * num);
                }
            }
        }
        return (int)arr.back();
    }
};
