// 748. Shortest Completing Word
#include "common.h"

// 统计 lp 中的字母频率（过滤非字母），遍历 words 找最短的、字母频率足以覆盖 lp 的词。
char* shortestCompletingWord(char* licensePlate, char** words, int wordsSize) {
    int need[26];
    for (int i = 0; i < 26; i++) need[i] = 0;
    // 统计 licensePlate 的小写字母频率
    for (char* p = licensePlate; *p; p++) {
        char c = *p;
        if (c >= 'a' && c <= 'z') need[c - 'a']++;
        else if (c >= 'A' && c <= 'Z') need[c - 'A']++;
    }

    char* best = NULL; int bestLen = INT_MAX;
    for (int w = 0; w < wordsSize; w++) {
        int cnt[26];
        for (int i = 0; i < 26; i++) cnt[i] = 0;
        for (char* p = words[w]; *p; p++) {
            char c = *p;
            if (c >= 'a' && c <= 'z') cnt[c - 'a']++;
            else if (c >= 'A' && c <= 'Z') cnt[c - 'A']++;
        }
        // 判断 cnt 是否覆盖 need 中所有字母且数量足够
        bool ok = true;
        for (int i = 0; i < 26; i++) {
            if (need[i] > cnt[i]) { ok = false; break; }
        }
        int len = (int)strlen(words[w]);
        if (ok && len < bestLen) { best = words[w]; bestLen = len; }
    }
    return best;
}
