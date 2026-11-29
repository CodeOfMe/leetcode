// 481. Magical String
#include "common.h"

// 魔数串：初始 s="1"，two 交替决定追加 2 或 1；按 s[i] 决定追加个数，统计 1 的个数 cnt
int magicalString(int n) {
    if (n <= 0) return 0;
    int cnt = 0;
    char* s = (char*)malloc(sizeof(char) * (2 * n + 2));
    s[0] = '1';
    int len = 1;
    bool two = true;
    for (int i = 0; i < n - 1; i++) {
        if (s[i] == '1') {
            cnt += 1;
            s[len++] = two ? '2' : '1';
        } else {
            s[len++] = two ? '2' : '1';
            s[len++] = two ? '2' : '1';
        }
        two = !two;
    }
    free(s);
    return (n != 1) ? cnt : 1;
}
