// 686. Repeated String Match
#include "common.h"

int repeatedStringMatch(char* a, char* b) {
    int la = strlen(a), lb = strlen(b);
    // 遍历从 1 到 lb/la+2 的范围，看 B 是否是 A 重复 i 次的子串
    int maxCnt = 2 + lb / la;
    for (int i = 1; i <= maxCnt; i++) {
        // 构造 A 重复 i 次的字符串
        char* cur = (char*)malloc(sizeof(char) * (la * i + 1));
        cur[0] = '\0';
        for (int k = 0; k < i; k++) strcat(cur, a);
        if (strstr(cur, b) != NULL) {
            free(cur);
            return i;
        }
        free(cur);
    }
    return -1;
}
