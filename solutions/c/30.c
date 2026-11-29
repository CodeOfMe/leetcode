// 30. Substring with Concatenation of All Words
#include "common.h"

// 对每个起点，按单词长度切片，逐个匹配词频表，全部匹配则记录起点
int* findSubstring(char* s, char** words, int wordsSize, int* returnSize) {
    *returnSize = 0;
    int ls = (int)strlen(s);
    if (ls == 0 || wordsSize == 0) return (int*)malloc(0);

    int l_word = (int)strlen(words[0]);
    int l_words = l_word * wordsSize;

    // 词频表：去重后每个唯一单词一个槽，cnt 记录需要匹配的次数
    int* cnt = (int*)malloc(sizeof(int) * wordsSize);
    for (int k = 0; k < wordsSize; k++) cnt[k] = 1;
    bool* dead = (bool*)calloc(wordsSize, sizeof(bool));
    for (int a = 0; a < wordsSize; a++) {
        if (dead[a]) continue;
        for (int b = a + 1; b < wordsSize; b++) {
            if (!dead[b] && strcmp(words[a], words[b]) == 0) {
                cnt[a]++;
                dead[b] = true;
            }
        }
    }

    int* res = (int*)malloc(sizeof(int) * ls);
    char* wbuf = (char*)malloc(sizeof(char) * (l_word + 1));

    for (int i = 0; i + l_words <= ls; i++) {
        int* cur = (int*)malloc(sizeof(int) * wordsSize);
        memcpy(cur, cnt, sizeof(int) * wordsSize);

        int j = i;
        bool ok = true;
        for (int t = 0; t < wordsSize; t++) {
            memcpy(wbuf, s + j, l_word);
            wbuf[l_word] = '\0';
            int found = -1;
            for (int k = 0; k < wordsSize; k++) {
                if (!dead[k] && cur[k] > 0 && strcmp(words[k], wbuf) == 0) { found = k; break; }
            }
            if (found < 0) { ok = false; break; }
            cur[found]--;
            j += l_word;
        }

        if (ok) {
            // 全部单词恰好用完：所有非 dead 槽计数归零
            bool empty = true;
            for (int k = 0; k < wordsSize; k++) if (!dead[k] && cur[k] != 0) { empty = false; break; }
            if (empty) res[(*returnSize)++] = i;
        }
        free(cur);
    }

    free(cnt); free(dead); free(wbuf);
    return res;
}
