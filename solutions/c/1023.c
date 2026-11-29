// 1023. Camelcase Matching
#include "common.h"

// 双指针：query 字符依次去匹配 pattern。
// 匹配上就前进；没匹配上但是大写字母说明多了一个大写，标记为不可能。
bool* camelMatch(char** queries, int queriesSize, char* pattern, int* returnSize) {
    bool* res = (bool*)malloc(sizeof(bool) * (queriesSize > 0 ? queriesSize : 1));
    int plen = (int)strlen(pattern);
    for (int i = 0; i < queriesSize; i++) {
        int j = 0;
        int wlen = (int)strlen(queries[i]);
        for (int k = 0; k < wlen; k++) {
            char c = queries[i][k];
            if (j < plen && c == pattern[j]) {
                j += 1;
            } else if (c >= 'A' && c <= 'Z') {
                // 多余的大写字母，永不匹配
                j = plen + 1;
            }
        }
        res[i] = (j == plen);
    }
    *returnSize = queriesSize;
    return res;
}
