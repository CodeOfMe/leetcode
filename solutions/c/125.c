// 125. Valid Palindrome
#include "common.h"

// 只保留字母与数字并转小写后，双指针判断是否回文
bool isPalindrome(char* s) {
    int n = (int)strlen(s);
    char* t = (char*)malloc(sizeof(char) * (n + 1));
    int m = 0;
    for (int i = 0; i < n; i++) {
        char c = s[i];
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) {
            if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
            t[m++] = c;
        }
    }
    bool ok = true;
    for (int i = 0, j = m - 1; i < j; i++, j--) {
        if (t[i] != t[j]) { ok = false; break; }
    }
    free(t);
    return ok;
}
