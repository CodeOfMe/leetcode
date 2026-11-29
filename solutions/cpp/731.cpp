// 731. My Calendar II
#include "common.h"
// MyCalendarTwo 管理双重预订：维护已预约列表与重叠区间列表
class MyCalendarTwo {
private:
    vector<pair<int, int>> overlaps;  // 已经重叠的区间列表
    vector<pair<int, int>> calendar;  // 已预约的区间列表

public:
    MyCalendarTwo() {}

    // 预约 [start, end)，若会导致三重预订则返回 false
    bool book(int start, int end) {
        for (auto& p : overlaps) {
            if (start < p.second && end > p.first) {  // 与已有重叠区间相交 -> 三重
                return false;
            }
        }
        for (auto& p : calendar) {
            if (start < p.second && end > p.first) {  // 与已预约区间相交 -> 记录重叠
                overlaps.emplace_back(max(start, p.first), min(end, p.second));
            }
        }
        calendar.emplace_back(start, end);  // 添加新预约
        return true;
    }
};
