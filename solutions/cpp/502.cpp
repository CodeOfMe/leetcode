// 502. IPO
#include "common.h"
class Solution {
public:
    int findMaximizedCapital(int k, int W, vector<int>& Profits, vector<int>& Capital) {
        // new 为按资本最小堆，pool 为按利润最大堆。每次把 capital<=W 的项目入 pool，
        // 再取最大利润累加到 W。忠实还原 Python 的双堆贪心。
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> newh;
        priority_queue<int> pool;
        for (int i = 0; i < (int)Capital.size(); i++) newh.push({Capital[i], Profits[i]});
        for (int i = 0; i < k; i++) {
            while (!newh.empty() && newh.top().first <= W) {
                pool.push(newh.top().second);
                newh.pop();
            }
            if (pool.empty()) break;
            W += pool.top();
            pool.pop();
        }
        return W;
    }
};
