// 3. Longest Substring Without Repeating Characters
#include "common.h"

// 滑动窗口：记录每个字符最近一次出现的位置，配合窗口起点 start
int lengthOfLongestSubstring(char* s) {
    int last[256];
    for (int i = 0; i < 256; i++) last[i] = -1;  // 字符上次出现位置，-1 表示未出现

    int max_len = 0, start = 0;  // 最大长度与窗口起点
    for (int i = 0; s[i]; i++) {
        int c = (unsigned char)s[i];
        // 如果当前字符已经出现过，并且上次位置在窗口内，则收缩起点
        if (last[c] >= start) {
            start = last[c] + 1;
        } else {
            // 否则用当前窗口长度刷新最大长度
            if (i - start + 1 > max_len) max_len = i - start + 1;
        }
        last[c] = i;  // 更新字符出现位置
    }
    return max_len;
}
