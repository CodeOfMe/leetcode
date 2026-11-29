// 1221. Split a String in Balanced Strings
#include "common.h"

int balancedStringSplit(char* s) {
    int res = 0, cnt = 0;
    // 遍历输入字符串 s 中的每一个字符 c
    for (int i = 0; s[i]; i++) {
        char c = s[i];
        if (c == 'L') cnt += 1;      // L 让平衡计数器 +1
        else if (c == 'R') cnt -= 1; // R 让平衡计数器 -1
        if (cnt == 0) res += 1;      // 计数归零说明找到一个平衡子串
    }
    return res;
}
