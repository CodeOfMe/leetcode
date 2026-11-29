// 649. Dota2 Senate
#include "common.h"

// 逐轮模拟：ban_r/ban_d 记录 R/D 阵营需禁掉对方的剩余次数
char* predictPartyVictory(char* senate) {
    char* res = (char*)malloc(16);
    int ban_r = 0, ban_d = 0;
    int n = (int)strlen(senate);

    // new 为下一轮存活参议员构成的字符串
    char* cur = (char*)malloc(n + 1);
    strcpy(cur, senate);
    char* nxt = (char*)malloc(n + 1);

    while (1) {
        int len = (int)strlen(cur);
        int r_cnt = 0, d_cnt = 0;
        int nlen = 0;
        for (int i = 0; i < len; i++) {
            char s = cur[i];
            if (s == 'R') {
                r_cnt += 1;
                if (ban_r > 0) ban_r -= 1;
                else { ban_d += 1; d_cnt -= 1; nxt[nlen++] = s; }
            } else if (s == 'D') {
                d_cnt += 1;
                if (ban_d > 0) ban_d -= 1;
                else { ban_r += 1; r_cnt -= 1; nxt[nlen++] = s; }
            }
        }
        nxt[nlen] = '\0';
        if (d_cnt < 0 && 0 < r_cnt) { strcpy(res, "Radiant"); break; }
        if (r_cnt < 0 && 0 < d_cnt) { strcpy(res, "Dire"); break; }
        strcpy(cur, nxt);
    }
    free(cur);
    free(nxt);
    return res;
}
