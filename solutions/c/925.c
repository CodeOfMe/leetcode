// 925. Long Pressed Name
#include "common.h"

// 判断 typed 是否为 name 的长按变形
bool isLongPressedName(char* name, char* typed) {
    int pre = -1;        // 前一个字符
    int i = 0;           // name 索引
    int nlen = (int)strlen(name);
    for (int p = 0; typed[p]; p++) {
        char c = typed[p];
        if (i < nlen && c == name[i]) {
            pre = name[i]; i++;   // 与 name 当前字符匹配，前进
        } else if (c != pre) {
            return false;         // 与长按的前一字符也不同
        }
    }
    return i == nlen;             // name 是否已全部匹配
}
