// 871. Minimum Number of Refueling Stops
#include "common.h"
class Solution {
public:
    // 忠实还原 Python 的堆解法：状态 (refill, -fuel, pos, index)，按 refill 作小顶堆
    int minRefuelStops(int target, int startFuel, vector<vector<int>>& stations) {
        // 元素 tuple(refill, negFuel, pos, index)，greater 实现小顶堆（按 refill 再按其它）
        using Node = tuple<int, long long, int, int>;
        priority_queue<Node, vector<Node>, greater<Node>> q;
        set<pair<int, int>> memo;
        q.push({0, -(long long)startFuel, 0, 0});
        int n = (int)stations.size();

        while (!q.empty()) {
            auto [refill, negFuel, pos, index] = q.top();
            q.pop();
            long long fuel = -negFuel;
            if (index == n && fuel - (target - pos) >= 0) return refill;
            else {
                int sPos = stations[index][0], add = stations[index][1];
                if (!memo.count({index, refill}) && fuel - (sPos - pos) >= 0) {
                    memo.insert({index, refill});
                    q.push({refill + 1, -(fuel - (sPos - pos) + add), sPos, index + 1}); // 加油
                    q.push({refill, -(fuel - (sPos - pos)), sPos, index + 1});           // 不加油
                }
            }
        }
        return -1;
    }
};
