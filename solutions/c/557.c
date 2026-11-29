// 557. Reverse Words in a String III
#include "common.h"

// 按空格分词，逐词反转，空格位置保持不变
char* reverseWords(char* s) {
    int n = (int)strlen(s);
    char* out = (char*)malloc(n + 1);
    int j = 0;  // 当前单词起始位置
    int pos = 0;
    for (int i = 0; i < n; i++) {
        if (i == n - 1) {
            // 最后一个字符：处理剩余部分并反转
            for (int k = i; k >= j; k--) out[pos++] = s[k];
            out[pos] = '\0';
            return out;
        }
        if (s[i] == ' ') {
            // 遇到空格：反转当前单词，保留空格
            for (int k = i - 1; k >= j; k--) out[pos++] = s[k];
            out[pos++] = ' ';
            j = i + 1;
        }
    }
    out[pos] = '\0';
    return out;
}
