// 28. Implement strStr()
#include "common.h"
class Solution {
public:
    // 用 string::find 查找 needle 在 haystack 中的起始索引，找不到返回 -1
    int strStr(string haystack, string needle) {
        return (int)haystack.find(needle);
    }
};
