// 242. Valid Anagram
#include "common.h"

// 与 Python 版 sorted(s)==sorted(t) 等价：统计每个字符频次比较（小写字母表）
bool isAnagram(char* s, char* t) {
    int cnt[26];
    memset(cnt, 0, sizeof(cnt));
    for (char* p = s; *p; p++) cnt[*p - 'a']++;
    for (char* p = t; *p; p++) cnt[*p - 'a']--;
    for (int i = 0; i < 26; i++)
        if (cnt[i] != 0) return false;
    return true;
}
