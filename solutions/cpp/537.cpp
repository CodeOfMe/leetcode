// 537. Complex Number Multiplication
#include "common.h"
class Solution {
public:
    // 解析形如 "2+3i" 的复数字符串：去末尾 'i'，按 '+' 分割取实部与虚部（虚部可带负号）。
    static pair<int,int> parse(const string& s) {
        string t = s.substr(0, s.size() - 1);   // 去掉末尾 'i'
        size_t pos = t.find('+');
        int re = stoi(t.substr(0, pos));
        int im = stoi(t.substr(pos + 1));
        return {re, im};
    }

    string complexNumberMultiply(string num1, string num2) {
        auto [ra, ia] = parse(num1);
        auto [rb, ib] = parse(num2);
        int real = ra * rb - ia * ib;
        int imag = ra * ib + rb * ia;
        return to_string(real) + "+" + to_string(imag) + "i";
    }
};
