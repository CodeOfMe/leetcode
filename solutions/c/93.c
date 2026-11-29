// 93. Restore IP Addresses
#include "common.h"

// 状态：当前段数值 cur，已构造的字符串 st
typedef struct { int cur; char st[20]; } State;

// 恢复给定数字串为所有可能的有效 IP 地址
char** restoreIpAddresses(char* s, int* returnSize) {
    *returnSize = 0;
    int n = (int)strlen(s);
    if (n > 12 || n < 4) return NULL;

    // 逐位扩展状态：当前段继续追加数字，或在段前加 '.' 另起一段
    State bfs[4096];
    int bfsLen = 1;
    bfs[0].cur = 0;
    bfs[0].st[0] = '\0';

    for (int idx = 0; idx < n; idx++) {
        int c = s[idx] - '0';
        State newStates[4096];
        int newLen = 0;
        for (int i = 0; i < bfsLen; i++) {
            int cur = bfs[i].cur;
            char* st = bfs[i].st;
            int len = (int)strlen(st);

            // 不加点：当前段数值追加一位（需 <=255，且不能出现前导 0）
            // 对应 Python: cur*10+c <= 255 and (st[-1:] != '0' or cur)
            int prev_char_is_zero = (len > 0 && st[len - 1] == '0');
            if (cur * 10 + c <= 255 && !(prev_char_is_zero && cur == 0)) {
                newStates[newLen].cur = cur * 10 + c;
                strcpy(newStates[newLen].st, st);
                newStates[newLen].st[len] = s[idx];
                newStates[newLen].st[len + 1] = '\0';
                newLen++;
            }

            // 加点：另起新段（需路径已非空）
            if (len > 0) {
                newStates[newLen].cur = c;
                strcpy(newStates[newLen].st, st);
                newStates[newLen].st[len] = '.';
                newStates[newLen].st[len + 1] = s[idx];
                newStates[newLen].st[len + 2] = '\0';
                newLen++;
            }
        }
        bfsLen = newLen;
        for (int i = 0; i < bfsLen; i++) bfs[i] = newStates[i];
    }

    // 过滤出恰好含 3 个点（共 4 段）的候选
    char** res = (char**)malloc(sizeof(char*) * 1024);
    int cnt = 0;
    for (int i = 0; i < bfsLen; i++) {
        int dots = 0;
        for (char* p = bfs[i].st; *p; p++) if (*p == '.') dots++;
        if (dots == 3) res[cnt++] = strdup(bfs[i].st);
    }
    *returnSize = cnt;
    return res;
}
