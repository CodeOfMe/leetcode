// 65. Valid Number
#include "common.h"

// 逐字符状态检查是否为有效数字（与 Python 思路一致，只认小写 e）
bool isNumber(char* s) {
    // 去除首尾空格
    while (*s == ' ') s++;
    char* end = s;
    while (*end) end++;
    while (end > s && end[-1] == ' ') end--;

    bool point_seen = false, e_seen = false, number_seen = false, number_after_e = true;
    int i = 0;
    for (char* p = s; p < end; p++, i++) {
        char c = *p;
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
            if (i && p[-1] != 'e') return false;
        } else {
            return false;
        }
    }
    return number_seen && number_after_e;
}
