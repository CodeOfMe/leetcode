// 824. Goat Latin
#include "common.h"

// 按空格分词，对每个单词：元音开头保留原词，辅音开头把首字母移到末尾；
// 然后加 "ma" 再加 (i+2) 个 'a'（忠实移植 Python 的 "a"*(i+2)），用空格连接。
static bool is_vowel(char c) {
    c = (char)tolower((unsigned char)c);
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

char* toGoatLatin(char* S) {
    // 分词
    char* words[100];
    int nw = 0;
    char* tmp = strdup(S);
    char* tok = strtok(tmp, " ");
    while (tok) { words[nw++] = tok; tok = strtok(NULL, " "); }

    // 估算总长度
    int total = 1;
    for (int i = 0; i < nw; i++) total += (int)strlen(words[i]) + 2 + (i + 2) + 1;
    char* out = (char*)malloc(total + 1);
    out[0] = '\0';

    for (int i = 0; i < nw; i++) {
        if (i > 0) strcat(out, " ");
        char* w = words[i];
        int len = (int)strlen(w);
        if (is_vowel(w[0])) {
            strcat(out, w);
        } else {
            strncat(out, w + 1, len - 1);
            char first[2] = { w[0], '\0' };
            strcat(out, first);
        }
        strcat(out, "ma");
        for (int k = 0; k < i + 2; k++) { char a[2] = { 'a', '\0' }; strcat(out, a); }
    }
    free(tmp);
    return out;
}
