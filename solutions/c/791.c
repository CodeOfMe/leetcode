// 791. Custom Sort String
#include "common.h"

// 按 S 给出的顺序重排 T；T 中不在 S 里的字符任意顺序附加在末尾
char* customSortString(char* S, char* T) {
    int cnt[26];
    memset(cnt, 0, sizeof(cnt));
    for (char* p = T; *p; p++) cnt[*p - 'a']++;   // 统计 T 中每个字符出现次数

    int inS[26];
    memset(inS, 0, sizeof(inS));
    char* res = (char*)malloc(strlen(T) + 1);
    int idx = 0;

    // 按 S 中字符顺序输出（去重：同一字符只输出一次）
    for (char* p = S; *p; p++) {
        int c = *p - 'a';
        if (!inS[c]) {
            inS[c] = 1;
            for (int k = 0; k < cnt[c]; k++) res[idx++] = (char)('a' + c);
        }
    }
    // 附加 T 中未出现在 S 里的字符
    for (int c = 0; c < 26; c++) {
        if (!inS[c])
            for (int k = 0; k < cnt[c]; k++) res[idx++] = (char)('a' + c);
    }
    res[idx] = 0;
    return res;
}
