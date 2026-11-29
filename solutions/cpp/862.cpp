// 862. Shortest Subarray with Sum at Least K
#include "common.h"
class Solution {
public:
    // 忠实还原 Python 的堆解法：堆按 (前缀和, 下标) 排序
    int shortestSubarray(vector<int>& A, int K) {
        using P = pair<long long, long long>; // (preSum, preIndex)
        priority_queue<P, vector<P>, greater<P>> heap;
        long long l = (1LL << 60), sm = 0;    // l 初始化为 inf
        heap.push({0, -1});                   // 初始 (0, -1) 处理边界

        for (int i = 0; i < (int)A.size(); i++) {
            sm += A[i];                       // 累加前缀和
            long long dif = sm - K;           // 目标差值
            // 堆顶满足条件或长度不再更优时弹出并更新最小长度
            while (!heap.empty() && (heap.top().first <= dif || (long long)i - heap.top().second >= l)) {
                auto [preSum, preIndex] = heap.top();
                heap.pop();
                if ((long long)i - preIndex < l) l = (long long)i - preIndex;
            }
            heap.push({sm, i});               // 当前前缀和入堆
        }
        return l == (1LL << 60) ? -1 : (int)l;
    }
};
