// 953. Verifying an Alien Dictionary
#include "common.h"

bool isAlienSorted(char** words, int wordsSize, char* order) {
    int ind[256];                 // 字符 -> 外星字母表中的次序
    for (int i = 0; i < 26; i++) ind[(unsigned char)order[i]] = i;

    for (int w = 0; w + 1 < wordsSize; w++) {
        char* a = words[w];
        char* b = words[w + 1];
        int la = (int)strlen(a), lb = (int)strlen(b);
        // 较短单词是较长单词前缀时，顺序错误
        if (la > lb && strncmp(a, b, lb) == 0) return false;
        for (int k = 0; k < la && k < lb; k++) {
            int x = ind[(unsigned char)a[k]], y = ind[(unsigned char)b[k]];
            if (x < y) break;     // 找到正确顺序，检查下一对
            else if (x > y) return false;
            // 相等则继续比较下一个字符
        }
    }
    return true;
}
