// 12. Integer to Roman
#include "common.h"
class Solution {
public:
    // 按 Python 题解思路：逐位（千/百/十/个）拼接，用「末两位」判断处理特殊组合
    string intToRoman(int num) {
        string s;
        auto tailIs = [&](const string& eq) { return s.size() >= 2 && s.substr(s.size() - 2) == eq; };
        auto rep = [&](char c, int k) { s.append(k, c); };

        rep('M', num / 1000);                                   // 千位
        if (num % 1000 >= 900) s += "CM"; else rep('D', (num % 1000) / 500);
        if (num % 500 >= 400 && !tailIs("CM")) s += "CD"; else rep('C', (num % 500) / 100);
        if (num % 100 >= 90) s += "XC"; else rep('L', (num % 100) / 50);
        if (num % 50 >= 40 && !tailIs("XC")) s += "XL"; else rep('X', (num % 50) / 10);
        if (num % 10 >= 9) s += "IX"; else rep('V', (num % 10) / 5);
        if (num % 5 >= 4 && !tailIs("IX")) s += "IV"; else rep('I', num % 5);
        return s;
    }
};
