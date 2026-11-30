// 826. Most Profit Assigning Work
#include "common.h"
class Solution {
public:
    // 把 (difficulty, profit) 按难度排序，工人能力升序，双指针维护当前可得最大利润。
    int maxProfitAssignment(vector<int>& difficulty, vector<int>& profit, vector<int>& worker) {
        int n = difficulty.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) {
            return difficulty[a] < difficulty[b];
        });
        sort(worker.begin(), worker.end());

        int res = 0, i = 0, maxp = 0;
        int m = worker.size();
        for (int k = 0; k < m; k++) {
            while (i < n && worker[k] >= difficulty[idx[i]]) {
                maxp = max(maxp, profit[idx[i]]);
                i++;
            }
            res += maxp;
        }
        return res;
    }
};
