// 415. Add Strings
#include "common.h"

class Solution {
public:
    // 从低位到高位逐位相加并处理进位，等价于 Python 把字符串当数值相加后转回字符串。
    string addStrings(string num1, string num2) {
        int i = (int)num1.size() - 1, j = (int)num2.size() - 1, carry = 0;
        string res;
        while (i >= 0 || j >= 0 || carry) {
            int d = carry;
            if (i >= 0) d += num1[i--] - '0';
            if (j >= 0) d += num2[j--] - '0';
            res.push_back(char('0' + d % 10));
            carry = d / 10;
        }
        reverse(res.begin(), res.end());
        return res;
    }
};
