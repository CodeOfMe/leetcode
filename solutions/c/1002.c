// 1002. Find Common Characters
#include "common.h"

// 统计每个字母在所有字符串中出现的最小次数，以及出现该字母的字符串数量。
// 最后把出现在所有字符串里的字母按最小频次加入结果。
char** commonChars(char** A, int ASize, int* returnSize) {
    int minCnt[26];
    int seenCnt[26];
    for (int i = 0; i < 26; i++) { minCnt[i] = INT_MAX; seenCnt[i] = 0; }

    for (int i = 0; i < ASize; i++) {
        int freq[26] = {0};
        for (const char* p = A[i]; *p; p++) freq[*p - 'a']++;
        for (int k = 0; k < 26; k++) {
            if (freq[k] > 0) {
                // 更新字母 k 的最小出现次数
                if (freq[k] < minCnt[k]) minCnt[k] = freq[k];
                // 记录字符 k 在字符串列表中出现的字符串数加一
                seenCnt[k] += 1;
            }
        }
    }

    // 先统计结果长度（ASize 为 0 时避免 INT_MAX 溢出）
    int total = 0;
    if (ASize > 0)
        for (int k = 0; k < 26; k++)
            if (seenCnt[k] == ASize) total += minCnt[k];

    char** res = (char**)malloc(sizeof(char*) * (total > 0 ? total : 1));
    *returnSize = 0;
    for (int k = 0; k < 26 && ASize > 0; k++) {
        if (seenCnt[k] == ASize) {
            for (int t = 0; t < minCnt[k]; t++) {
                char* s = (char*)malloc(2);
                s[0] = (char)('a' + k);
                s[1] = '\0';
                res[(*returnSize)++] = s;
            }
        }
    }
    return res;
}
