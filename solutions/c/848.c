// 848. Shifting Letters
#include "common.h"

// sm 为剩余字符（含当前字符）的累积偏移量，逐个字符前移
char* shiftingLetters(char* s, int* shifts, int shiftsSize) {
    // 初始累积偏移：所有 shift 对 26 取模后再求和取模
    long long sm = 0;
    for (int i = 0; i < shiftsSize; i++) sm += shifts[i] % 26;
    sm %= 26;

    int n = (int)strlen(s);
    char* res = (char*)malloc(sizeof(char) * (n + 1));
    for (int i = 0; i < n; i++) {
        // Python 的 % 对负数结果非负，这里手动归一化
        long long m = ((sm % 26) + 26) % 26;
        long long move = (long long)s[i] + m;
        if (move > 122) move -= 26;
        res[i] = (char)move;
        sm -= shifts[i];
    }
    res[n] = '\0';
    return res;
}
