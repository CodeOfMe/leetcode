// 984. String Without AAA or BBB
#include "common.h"

// 贪心构造：每次根据当前剩余数量挑 1 或 2 个字符，避免连续 3 个相同
char* strWithout3a3b(int A, int B) {
    int total = A + B;
    char* res = (char*)malloc(total + 1);
    int idx = 0;
    while (A || B) {
        int a, b;
        if (A >= B) {
            a = (A >= 2) ? 2 : 1;
            b = (A - a - B < 1 && B >= 2) ? 2 : (B ? 1 : 0);
            for (int k = 0; k < a; k++) res[idx++] = 'a';
            for (int k = 0; k < b; k++) res[idx++] = 'b';
        } else {
            b = (B >= 2) ? 2 : 1;
            a = (B - b - A < 1 && A >= 2) ? 2 : (A ? 1 : 0);
            for (int k = 0; k < b; k++) res[idx++] = 'b';
            for (int k = 0; k < a; k++) res[idx++] = 'a';
        }
        A -= a; B -= b;
    }
    res[idx] = '\0';
    return res;
}
