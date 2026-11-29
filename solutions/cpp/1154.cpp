// 1154. Day of the Year
#include "common.h"
class Solution {
public:
    int dayOfYear(string date) {
        int cnt[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        // 按 '-' 解析年、月、日
        int y = stoi(date.substr(0, 4));
        int m = stoi(date.substr(5, 2));
        int d = stoi(date.substr(8, 2));
        int days = d;
        for (int i = 0; i < m - 1; i++) days += cnt[i];
        if (m > 2) {
            if (y % 400 == 0) days += 1;
            else if (y % 100 == 0) { /* 非闰年 */ }
            else if (y % 4 == 0) days += 1;
        }
        return days;
    }
};
