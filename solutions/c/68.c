// 68. Text Justification
#include "common.h"

// 贪心逐行填充，除最后一行外两端对齐
char** fullJustify(char** words, int wordsSize, int maxWidth, int* returnSize) {
    char** res = (char**)malloc(sizeof(char*) * wordsSize);
    int cnt = 0;

    int used = 0;                 // 当前行所有单词字符数
    int* line = (int*)malloc(sizeof(int) * wordsSize); // 当前行单词在 words 中的下标
    int nline = 0;

    for (int i = 0; i < wordsSize; i++) {
        int lenw = (int)strlen(words[i]);
        if (nline == 0 || lenw + used + nline <= maxWidth) {
            used += lenw;
            line[nline++] = i;
        } else {
            char* buf = (char*)malloc(sizeof(char) * (maxWidth + 1));
            int p = 0;
            if (nline == 1) {
                strcpy(buf + p, words[line[0]]); p += (int)strlen(words[line[0]]);
                for (int t = 0; t < maxWidth - used; t++) buf[p++] = ' ';
            } else {
                int br = (maxWidth - used) / (nline - 1);
                int extra = (maxWidth - used) % (nline - 1);
                for (int k = 0; k < nline; k++) {
                    if (k > 0) {
                        int sp = br + (k - 1 < extra ? 1 : 0);
                        for (int t = 0; t < sp; t++) buf[p++] = ' ';
                    }
                    strcpy(buf + p, words[line[k]]); p += (int)strlen(words[line[k]]);
                }
            }
            buf[p] = '\0';
            res[cnt++] = buf;
            used = lenw;
            nline = 1;
            line[0] = i;
        }
    }
    // 最后一行左对齐，末尾补空格
    char* buf = (char*)malloc(sizeof(char) * (maxWidth + 1));
    int p = 0;
    for (int k = 0; k < nline; k++) {
        if (k > 0) buf[p++] = ' ';
        strcpy(buf + p, words[line[k]]); p += (int)strlen(words[line[k]]);
    }
    for (int t = p; t < maxWidth; t++) buf[p++] = ' ';
    buf[p] = '\0';
    res[cnt++] = buf;

    free(line);
    *returnSize = cnt;
    return res;
}
