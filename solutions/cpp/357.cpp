// 357. 统计各位数字都不同的数字个数
#include "common.h"

class Solution {
public:
    // 用预计算数组直接返回，避免重复计算
    int countNumbersWithUniqueDigits(int n) {
        vector<int> unique_digit_counts = {1, 10, 91, 739, 5275, 32491, 168571, 712891, 2345851, 5611771, 8877691};
        return unique_digit_counts[n % 11];
    }
};
