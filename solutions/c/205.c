// 205. Isomorphic Strings
#include "common.h"

// 判断两个字符串是否同构（双向一一对应）
bool isIsomorphic(char* s, char* t) {
    // 判断两个字符串长度是否相等
    if (strlen(s) != strlen(t)) return false;

    // 用两张映射表对应 Python 的字典 dic 与其 values：
    // s2t 记录 s[i] -> t[i]，t2s 记录 t[i] 是否已被使用
    signed char s2t[256];
    signed char t2s[256];
    for (int i = 0; i < 256; i++) { s2t[i] = -1; t2s[i] = -1; }

    for (; *s; s++, t++) {
        unsigned char a = (unsigned char)*s;
        unsigned char b = (unsigned char)*t;
        if (s2t[a] == -1 && t2s[b] == -1) {
            // 当前字符在字典中没有映射且目标字符未被使用，建立对应关系
            s2t[a] = (signed char)b;
            t2s[b] = (signed char)a;
        } else if (s2t[a] != (signed char)b) {
            // 已有映射但不匹配，返回 false
            return false;
        }
    }

    return true; // 完成遍历，返回 true
}
