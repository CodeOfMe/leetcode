// 648. Replace Words
#include "common.h"

// 线性查找集合判断 word 的前 len 个字符是否等于某个词根
static int setContains(char** set, int setSize, const char* word, int len) {
    for (int i = 0; i < setSize; i++) {
        if ((int)strlen(set[i]) == len && strncmp(set[i], word, len) == 0)
            return 1;
    }
    return 0;
}

char* replaceWords(char** dictionary, int dictionarySize, char* sentence) {
    // 用动态字符数组拼接结果（长度不超过原句）
    int cap = (int)strlen(sentence) + 1;
    char* out = (char*)malloc(cap);
    (void)cap;
    int olen = 0;

    int n = (int)strlen(sentence);
    int i = 0;
    int first = 1;
    while (i < n) {
        // 跳过分隔空格
        while (i < n && sentence[i] == ' ') i++;
        if (i >= n) break;
        int start = i;
        while (i < n && sentence[i] != ' ') i++;
        int wlen = i - start;        // 当前单词长度

        // 寻找最短前缀（与原解一致：前缀长度只到 wlen-1）
        int best = -1;
        for (int l = 1; l < wlen; l++) {
            if (setContains(dictionary, dictionarySize, sentence + start, l)) {
                best = l;
                break;
            }
        }
        if (!first) out[olen++] = ' ';
        first = 0;
        if (best >= 0) {
            memcpy(out + olen, sentence + start, best);
            olen += best;
        } else {
            memcpy(out + olen, sentence + start, wlen);
            olen += wlen;
        }
    }
    out[olen] = '\0';
    return out;
}
