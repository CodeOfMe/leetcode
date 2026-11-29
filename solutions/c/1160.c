// 1160. Find Words That Can Be Formed with Characters
#include "common.h"

// 统计每个单词的字符频率，若都不超过 chars 的频率即可组成，累加其长度
int countCharacters(char** words, int wordsSize, char* chars) {
    int cc[26] = {0};
    for (char* p = chars; *p; p++) cc[*p - 'a']++;
    int total = 0;
    for (int i = 0; i < wordsSize; i++) {
        int wc[26] = {0};
        int len = 0, ok = 1;
        for (char* p = words[i]; *p; p++) {
            wc[*p - 'a']++;
            len++;
        }
        for (int k = 0; k < 26; k++) {
            if (wc[k] > cc[k]) { ok = 0; break; }
        }
        if (ok) total += len;
    }
    return total;
}
