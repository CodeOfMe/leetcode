// 28. Implement strStr()
#include "common.h"

// 用 strstr 查找 needle 在 haystack 中的起始索引，找不到返回 -1
int strStr(char* haystack, char* needle) {
    char* p = strstr(haystack, needle);
    return p ? (int)(p - haystack) : -1;
}
