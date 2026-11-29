// 166. Fraction to Recurring Decimal
#include "common.h"

class Solution {
public:
    // 将分数转换为小数形式。用 long long 防止 INT_MIN 取绝对值/相乘溢出（Python 用任意精度）。
    string fractionToDecimal(int numerator, int denominator) {
        long long n = numerator, d = denominator;
        string res;
        // 根据符号决定是否需要负号（用异或判断，避免 n*d 溢出）
        if ((n < 0) ^ (d < 0)) res += "-";
        if (n < 0) n = -n;
        if (d < 0) d = -d;

        // 整数部分
        res += to_string(n / d);
        n %= d;
        if (n == 0) return res;

        // 小数部分
        res += ".";

        // 记录出现循环的余数及其在 res 中的位置（对应 Python 的 dict）
        unordered_map<long long, int> mp;
        mp[n] = (int)res.size();
        while (n) {
            n *= 10;
            res += char('0' + n / d);
            n %= d;
            auto it = mp.find(n);
            if (it != mp.end()) {
                // 再次出现相同余数，进入循环：在 it->second 处插入 '('，末尾加 ')'
                res.insert(it->second, "(");
                res += ")";
                break;
            }
            mp[n] = (int)res.size();
        }
        return res;
    }
};
