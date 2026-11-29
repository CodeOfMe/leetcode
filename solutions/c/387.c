// 387. First Unique Character in a String
#include "common.h"

// 统计每个字符出现次数，第二次遍历找第一个计数为 1 的索引
int firstUniqChar(char* s) {
    int cnt[256] = {0};
    for (int i = 0; s[i]; i++) cnt[(unsigned char)s[i]]++;
    for (int i = 0; s[i]; i++)
        if (cnt[(unsigned char)s[i]] == 1) return i;
    return -1;
}
