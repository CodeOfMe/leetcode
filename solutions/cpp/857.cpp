// 857. Minimum Cost to Hire K Workers
#include "common.h"
#include <array>

class Solution {
public:
    // 按工资/质量比值排序，维护大小为 K 的最大质量堆
    double mincostToHireWorkers(vector<int>& quality, vector<int>& wage, int k) {
        int n = (int)quality.size();
        vector<array<double, 3>> workers;   // {ratio, q, w}
        for (int i = 0; i < n; i++)
            workers.push_back({(double)wage[i] / quality[i], (double)quality[i], (double)wage[i]});
        sort(workers.begin(), workers.end());

        priority_queue<int> heap;   // 最大堆保存质量
        double sumq = 0, res = 1e18;   // 对应 float("inf")
        for (auto& wk : workers) {
            double ratio = wk[0];
            int q = (int)wk[1];
            heap.push(q);
            sumq += q;
            if ((int)heap.size() > k) {   // 弹出质量最大的工人
                sumq -= heap.top();
                heap.pop();
            }
            if ((int)heap.size() == k)    // 恰好 K 人时更新最小成本
                res = min(res, ratio * sumq);
        }
        return res;
    }
};
