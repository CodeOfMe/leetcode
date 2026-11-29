// 65. Valid Number
#include "common.h"
class Solution {
public:
    bool isNumber(string s) {
        // 首尾去空格后逐字符检查（只认小写 e）
        size_t start = s.find_first_not_of(' ');
        if (start == string::npos) return false;
        size_t end = s.find_last_not_of(' ');
        bool point_seen = false, e_seen = false, number_seen = false, number_after_e = true;
        for (size_t i = start; i <= end; i++) {
            char c = s[i];
            if (c >= '0' && c <= '9') {
                number_seen = number_after_e = true;
            } else if (c == '.') {
                if (e_seen || point_seen) return false;
                point_seen = true;
            } else if (c == 'e') {
                if (e_seen || !number_seen) return false;
                number_after_e = false;
                e_seen = true;
            } else if (c == '-' || c == '+') {
                if (i != start && s[i - 1] != 'e') return false;
            } else {
                return false;
            }
        }
        return number_seen && number_after_e;
    }
};
