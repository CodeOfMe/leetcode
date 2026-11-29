// 8. String to Integer (atoi)
#include "common.h"
#include <cctype>
class Solution {
public:
    int myAtoi(string s) {
        int i = 0;
        while (i < (int)s.size() && isspace((unsigned char)s[i])) i++;  // lstrip
        int sign = 1;
        if (i < (int)s.size() && (s[i] == '+' || s[i] == '-')) {  // 可选符号
            if (s[i] == '-') sign = -1;
            i++;
        }
        long long val = 0;
        while (i < (int)s.size() && isdigit((unsigned char)s[i])) {
            val = val * 10 + (s[i] - '0');
            if (sign == 1 && val > INT_MAX) return INT_MAX;
            if (sign == -1 && -val < INT_MIN) return INT_MIN;
            i++;
        }
        return (int)(sign * val);
    }
};
