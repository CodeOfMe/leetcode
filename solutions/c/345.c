// 345. Reverse Vowels of a String
#include "common.h"

static bool is_vowel(char c) {
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
           c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U';
}

// 只翻转字符串中元音字母的相对顺序，原地修改
char* reverseVowels(char* s) {
    int len = (int)strlen(s);
    // 收集所有元音到 r
    char* r = (char*)malloc(len + 1);
    int n = 0;
    for (int i = 0; i < len; i++) {
        if (is_vowel(s[i])) r[n++] = s[i];
    }
    // 遇到元音则从 r 末尾弹出替换（栈式），非元音保持
    for (int i = 0; i < len; i++) {
        if (is_vowel(s[i])) s[i] = r[--n];
    }
    free(r);
    return s;
}
