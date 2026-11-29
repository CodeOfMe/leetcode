// 752. Open the Lock
#include "common.h"

// 广度优先搜索所有转盘状态。moved 是已访问/禁用集合，逐层扩展直到命中 target。
// 状态是 4 位数字串，用整数 0..9999 编码，配 visited 数组。
static inline bool dead(int* deadends, int dn, int s) {
    for (int i = 0; i < dn; i++) if (deadends[i] == s) return true;
    return false;
}

int openLock(char** deadends, int deadendsSize, char* target) {
    int tgt = atoi(target);
    // 起始状态 "0000" 在禁用列表中直接失败
    if (dead(deadends, deadendsSize, 0)) return -1;
    if (tgt == 0) return 0;

    bool moved[10000];
    for (int i = 0; i < 10000; i++) moved[i] = false;
    for (int i = 0; i < deadendsSize; i++) {
        int d = atoi(deadends[i]);
        if (d >= 0 && d < 10000) moved[d] = true;
    }

    // 每一位 +1/-1 的转盘移动表
    int move[10][2];
    for (int i = 0; i < 10; i++) { move[i][0] = (i + 1) % 10; move[i][1] = (i + 9) % 10; }

    int* q = (int*)malloc(sizeof(int) * 10000);
    int* newq = (int*)malloc(sizeof(int) * 10000);
    int qn = 0; q[qn++] = 0;
    moved[0] = true;
    int cnt = 0;

    while (qn > 0) {
        cnt++;
        int nn = 0;
        for (int qi = 0; qi < qn; qi++) {
            int s = q[qi];
            // 拆成 4 位数字（高位在前）
            int d[4];
            d[0] = s / 1000; d[1] = (s / 100) % 10; d[2] = (s / 10) % 10; d[3] = s % 10;
            for (int i = 0; i < 4; i++) {
                int orig = d[i];
                for (int k = 0; k < 2; k++) {
                    d[i] = move[orig][k];
                    int cur = d[0] * 1000 + d[1] * 100 + d[2] * 10 + d[3];
                    if (!moved[cur]) {
                        if (cur == tgt) { free(q); free(newq); return cnt; }
                        moved[cur] = true;
                        newq[nn++] = cur;
                    }
                }
                d[i] = orig;
            }
        }
        // 更新队列为当前新的转盘状态列表
        int* tmp = q; q = newq; newq = tmp; qn = nn;
    }
    free(q); free(newq);
    return -1;
}
