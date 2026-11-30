// 344. Reverse String
#include "common.h"

// 原地反转字符串
void reverseString(char* s, int sSize) {
    // 遍历前半部分，交换 i 与对称位置 sSize - i - 1
    for (int i = 0; i < sSize / 2; i++) {
        char t = s[i];
        s[i] = s[sSize - i - 1];
        s[sSize - i - 1] = t;
    }
}
