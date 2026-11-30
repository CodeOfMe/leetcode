// 917. Reverse Only Letters
#include "common.h"
#include <ctype.h>

char* reverseOnlyLetters(char* S) {
    // 双指针：跳过非字母，只在字母之间交换，等价于把字母倒序回填
    int n = (int)strlen(S);
    int i = 0, j = n - 1;
    while (i < j) {
        while (i < j && !isalpha((unsigned char)S[i])) i++;
        while (i < j && !isalpha((unsigned char)S[j])) j--;
        if (i < j) {
            char t = S[i]; S[i] = S[j]; S[j] = t;
            i++; j--;
        }
    }
    return S;
}
