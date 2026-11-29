// 1154. Day of the Year
#include "common.h"

// 给定 "YYYY-MM-DD" 字符串，返回是该年第几天
int dayOfYear(char* date) {
    int cnt[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int y, m, d;
    sscanf(date, "%d-%d-%d", &y, &m, &d);
    int days = d;
    for (int i = 0; i < m - 1; i++) days += cnt[i];
    // 月份大于 2 时才考虑闰年
    if (m > 2) {
        if (y % 400 == 0) days += 1;
        else if (y % 100 == 0) { /* 非闰年 */ }
        else if (y % 4 == 0) days += 1;
    }
    return days;
}
