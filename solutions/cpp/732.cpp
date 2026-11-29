// 732. My Calendar III
#include "common.h"
// MyCalendarThree 维护有序的事件点序列，返回当前最大重叠次数
class MyCalendarThree {
private:
    vector<pair<int, int>> times;  // (时间点, +1 表示开始 / -1 表示结束)，按时间排序

public:
    MyCalendarThree() {}

    int book(int start, int end) {
        // 插入开始时间(权重 1)和结束时间(权重 -1)，保持有序
        times.insert(lower_bound(times.begin(), times.end(), make_pair(start, 1)), make_pair(start, 1));
        times.insert(lower_bound(times.begin(), times.end(), make_pair(end, -1)), make_pair(end, -1));

        int res = 0, cur = 0;
        for (auto& p : times) {
            cur += p.second;        // 累加当前活动数
            res = max(res, cur);    // 更新最大重叠次数
        }
        return res;
    }
};
