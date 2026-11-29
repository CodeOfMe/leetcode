// 860. Lemonade Change
#include "common.h"

// 贪心：统计 5 元和 10 元张数，对每位顾客尝试正确找零
bool lemonadeChange(int* bills, int billsSize) {
    int five = 0, ten = 0; // 5 元和 10 元的张数
    for (int i = 0; i < billsSize; i++) {
        int num = bills[i];
        if (num == 5) {
            five += 1;
        } else if (num == 10 && five) {
            ten += 1;
            five -= 1;
        } else if (num == 20 && five && ten) {
            // 20 元优先用 5+10 找零
            five -= 1;
            ten -= 1;
        } else if (num == 20 && five >= 3) {
            // 否则用三张 5 元找零
            five -= 3;
        } else {
            return false; // 无法找零
        }
    }
    return true;
}
