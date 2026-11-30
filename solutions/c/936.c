// 936. Stamping The Sequence
#include "common.h"

static char* g_stamp;
static int g_m;

// 检查当前窗口能否被 stamp 覆盖：'*' 跳过，其余必须与 stamp 相等，且至少有一个真实匹配
static int okay(const char* s) {
    int ret = 0;
    for (int i = 0; i < g_m; i++) {
        char c1 = s[i], c2 = g_stamp[i];
        if (c1 == '*') continue;
        else if (c1 != c2) return 0;
        else ret = 1;
    }
    return ret;
}

int* movesToStamp(char* stamp, char* target, int* returnSize) {
    g_stamp = stamp;
    g_m = (int)strlen(stamp);
    int n = (int)strlen(target);
    int* arr = (int*)malloc(sizeof(int) * n * n);  // 最多 n*n 次操作上限
    int cnt = 0;

    // 掩码全 '*' 表示完全匹配
    char full = 1;
    int move = 0, mx = 10 * n;
    while (move < mx) {
        int pre = move;
        for (int i = 0; i <= n - g_m; i++) {
            if (okay(target + i)) {
                move++;
                arr[cnt++] = i;  // 记录顺序，最后整体反转对应 Python 的头插
                for (int k = 0; k < g_m; k++) target[i + k] = '*';
            }
        }
        // 判断 target 是否已全为 '*'
        full = 1;
        for (int i = 0; i < n; i++) if (target[i] != '*') { full = 0; break; }
        if (full) {
            for (int a = 0, b = cnt - 1; a < b; a++, b--) { int t = arr[a]; arr[a] = arr[b]; arr[b] = t; }
            *returnSize = cnt;
            return arr;
        }
        if (move == pre) break;
    }
    *returnSize = 0;
    return arr;
}
