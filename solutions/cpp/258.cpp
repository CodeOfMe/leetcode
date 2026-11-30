// 258. Add Digits
#include "common.h"
class Solution {
public:
    // 反复求各位数字之和，直到结果为一位数（等价于 Python 版的字符串循环求和）
    int addDigits(int num) {
        while (num >= 10) {
            int s = 0;
            while (num > 0) { s += num % 10; num /= 10; }
            num = s;
        }
        return num;
    }
};
