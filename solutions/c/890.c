// 890. Find and Replace Pattern
#include "common.h"

char** findAndReplacePattern(char** words, int wordsSize, char* pattern, int* returnSize) {
    char** res = (char**)malloc(sizeof(char*) * (wordsSize > 0 ? wordsSize : 1));
    int cnt = 0;
    int pl = (int)strlen(pattern);
    for (int w = 0; w < wordsSize; w++) {
        char* word = words[w];
        int mp12[256], mp21[256];                          // 双向字符映射
        for (int i = 0; i < 256; i++) { mp12[i] = -1; mp21[i] = -1; }
        bool match = true;
        for (int i = 0; i < pl; i++) {
            int c1 = (unsigned char)word[i], c2 = (unsigned char)pattern[i];
            if ((mp12[c1] != -1 && mp12[c1] != c2) || (mp21[c2] != -1 && mp21[c2] != c1)) {
                match = false; break;                      // 映射冲突，不匹配
            }
            mp12[c1] = c2; mp21[c2] = c1;
        }
        if (match) res[cnt++] = word;
    }
    *returnSize = cnt; return res;
}
