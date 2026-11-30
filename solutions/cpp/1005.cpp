// 1005. Largest Sum of Array After K Negations
#include "common.h"

class Solution {
public:
    int largestSumAfterKNegations(vector<int>& A, int K) {
        // 将数组转换为最小堆，以便高效地获取最负元素
        priority_queue<int, vector<int>, greater<int>> pq(A.begin(), A.end());

        for (int i = 0; i < K; i++) {
            int val = pq.top(); pq.pop(); // 弹出并处理最负的元素
            pq.push(-val);                 // 推入其相反数
        }

        int sum = 0;
        while (!pq.empty()) { sum += pq.top(); pq.pop(); } // 返回堆中所有元素之和
        return sum;
    }
};
