// 916. Word Subsets
#include "common.h"

char** wordSubsets(char** A, int ASize, char** B, int BSize, int* returnSize) {
    // 先求出 B 中每个字母在所有单词里出现次数的最大值
    int need[26];
    for (int k = 0; k < 26; k++) need[k] = 0;
    for (int i = 0; i < BSize; i++) {
        int bc[26];
        for (int k = 0; k < 26; k++) bc[k] = 0;
        for (char* p = B[i]; *p; p++) bc[*p - 'a']++;
        for (int k = 0; k < 26; k++) if (bc[k] > need[k]) need[k] = bc[k];
    }

    char** res = (char**)malloc(sizeof(char*) * ASize);
    int cnt = 0;
    for (int i = 0; i < ASize; i++) {
        int ac[26];
        for (int k = 0; k < 26; k++) ac[k] = 0;
        for (char* p = A[i]; *p; p++) ac[*p - 'a']++;
        int ok = 1;
        for (int k = 0; k < 26; k++) if (ac[k] < need[k]) { ok = 0; break; }
        if (ok) res[cnt++] = A[i];
    }
    *returnSize = cnt;
    return res;
}
