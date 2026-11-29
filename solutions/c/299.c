// 299. Bulls and Cows
#include "common.h"

// 用两个计数器 s 和 g 分别记录 secret 与 guess 中尚未匹配的数字个数，
// 一次遍历同时统计 bulls（位置正确）与 cows（数字正确位置错误）。
char* getHint(char* secret, char* guess) {
    int s[10] = {0}, g[10] = {0};
    int a = 0, b = 0;
    int n = (int)strlen(secret);
    for (int i = 0; i < n; i++) {
        int ds = secret[i] - '0';
        int dg = guess[i] - '0';
        if (ds == dg) {
            a++;
            continue;
        }
        // guess 的数字在 secret 里之前出现过，可配对
        if (s[dg] > 0) {
            b++; s[dg]--; g[dg]++;
        }
        // secret 的数字在 guess 里之前出现过，可配对
        if (g[ds] > 0) {
            b++; g[ds]--; s[ds]++;
        }
    }
    char* res = (char*)malloc(32);
    sprintf(res, "%dA%dB", a, b);
    return res;
}
