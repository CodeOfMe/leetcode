// 389. Find the Difference
#include "common.h"

// 统计 t 与 s 的字符计数差，多出来的那个字符计数为 1
char findTheDifference(char* s, char* t) {
    int cnt[256] = {0};
    for (int i = 0; t[i]; i++) cnt[(unsigned char)t[i]]++;
    for (int i = 0; s[i]; i++) cnt[(unsigned char)s[i]]--;
    for (int i = 0; i < 256; i++)
        if (cnt[i] > 0) return (char)i;
    return '?';
}
