// 860. Lemonade Change
#include "common.h"
class Solution {
public:
    // 贪心：统计 5 元和 10 元张数，对每位顾客尝试正确找零
    bool lemonadeChange(vector<int>& bills) {
        int five = 0, ten = 0; // 5 元和 10 元的张数
        for (int num : bills) {
            if (num == 5) {
                five += 1;
            } else if (num == 10 && five) {
                ten += 1;
                five -= 1;
            } else if (num == 20 && five && ten) {
                five -= 1;   // 20 元优先用 5+10 找零
                ten -= 1;
            } else if (num == 20 && five >= 3) {
                five -= 3;   // 否则用三张 5 元找零
            } else {
                return false; // 无法找零
            }
        }
        return true;
    }
};
