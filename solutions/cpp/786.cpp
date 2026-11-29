// 786. Kth Smallest Prime Fraction
#include "common.h"
#include <tuple>
class Solution {
public:
    // 用最小堆枚举分数，返回第 K 小的质分数 [分子, 分母]
    vector<int> kthSmallestPrimeFraction(vector<int>& A, int K) {
        int n = (int)A.size();
        // 堆元素：(分数值, 分子下标 l, 分母下标 r)，greater 使其成为最小堆
        using Node = tuple<double, int, int>;
        priority_queue<Node, vector<Node>, greater<Node>> heap;
        set<pair<int, int>> used;

        heap.push({(double)A[0] / A[n - 1], 0, n - 1});
        used.insert({0, n - 1});

        int l = 0, r = n - 1;
        for (int i = 0; i < K; i++) {
            if (heap.empty()) break;            // 堆空则结束
            auto [cur, l2, r2] = heap.top(); heap.pop();
            l = l2; r = r2;

            // 左侧下一个分数组合 (l+1, r)
            if (l + 1 < r && !used.count({l + 1, r})) {
                heap.push({(double)A[l + 1] / A[r], l + 1, r});
                used.insert({l + 1, r});
            }
            // 右侧上一个分数组合 (l, r-1)
            if (l < r - 1 && !used.count({l, r - 1})) {
                heap.push({(double)A[l] / A[r - 1], l, r - 1});
                used.insert({l, r - 1});
            }
        }
        return {A[l], A[r]};
    }
};
