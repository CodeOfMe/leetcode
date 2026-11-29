// 1185. Day of the Week
#include "common.h"

// 用 Sakamoto 算法计算星期，对应 Python 的 date(...).strftime("%A")
static char* names[7] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
static int t[12] = {0, 3, 2, 5, 0, 3, 5, 6, 1, 4, 6, 4};

char* dayOfTheWeek(int day, int month, int year) {
    int y = year;
    if (month < 3) y -= 1;
    int w = (y + y / 4 - y / 100 + y / 400 + t[month - 1] + day) % 7;
    return names[w];
}
