// 1109. 航班预订统计
#include "common.h"
class Solution {
public:
    // 解决航班预定问题。
    // bookings: 预定的区间和人数；n: 航班数量
    // 返回每个航班预定的人数数组
    vector<int> corpFlightBookings(vector<vector<int>>& bookings, int n) {
        // 初始化结果列表，长度为n
        vector<int> res(n, 0);

        // 将每个区间拆成两个事件：起点 +k，终点后一位 -k，按位置排序
        vector<pair<int, int>> events;
        for (auto &b : bookings) {
            int i = b[0], j = b[1], k = b[2];
            events.push_back({i - 1, k});
            events.push_back({j, -k});
        }
        sort(events.begin(), events.end());

        // 用于遍历的索引和当前累计值
        int i = 0, cur = 0;
        for (auto &e : events) {
            int j = e.first, val = e.second;
            // 增加索引直到遍历到当前预定区间的右边界
            while (i < j) {
                res[i] = cur;
                i += 1;
            }
            // 更新累计值
            cur += val;
        }

        return res;
    }
};
