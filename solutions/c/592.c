// 592. Fraction Addition
#include "common.h"

static long long gcd_ll(long long a, long long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

static long long lcm_ll(long long x, long long y) {
    if (x == 0 || y == 0) return 0;
    long long g = gcd_ll(x, y);
    long long v = x / g;
    if (v < 0) v = -v;
    return v * y;
}

// 解析字符串中的一个分数片段，返回分子 l 和分母 r
static void calc(const char* e, int i, long long* l_out, long long* r_out) {
    int n = (int)strlen(e);
    int l = i - 1, r = i + 1;
    while (l > 0 && e[l - 1] >= '0' && e[l - 1] <= '9') l -= 1;
    while (r < n - 1 && e[r + 1] >= '0' && e[r + 1] <= '9') r += 1;
    long long num;
    char buf[32];
    int len = i - l;
    memcpy(buf, e + l, len);
    buf[len] = '\0';
    num = strtoll(buf, NULL, 10);
    if (l > 0 && e[l - 1] == '-') num = -num;
    long long den = strtoll(e + i + 1, NULL, 10);
    (void)den;
    len = r - (i + 1) + 1;
    memcpy(buf, e + i + 1, len);
    buf[len] = '\0';
    den = strtoll(buf, NULL, 10);
    *l_out = num;
    *r_out = den;
}

// 计算分子和分母
char* fractionAddition(char* expression) {
    long long num = 0, den = 1;
    int started = 0;
    int n = (int)strlen(expression);
    for (int i = 0; i < n; i++) {
        if (expression[i] == '/') {
            long long l2, d2;
            calc(expression, i, &l2, &d2);
            if (!started) {
                num = l2;
                den = d2;
                started = 1;
            } else {
                long long newD = lcm_ll(den, d2);
                long long newN = num * (newD / den) + l2 * (newD / d2);
                if (newN) {
                    long long g = gcd_ll(newD, newN);
                    num = newN / g;
                    den = newD / g;
                } else {
                    num = 0;
                    den = 1;
                }
            }
        }
    }
    char* res = (char*)malloc(64);
    snprintf(res, 64, "%lld/%lld", num, den);
    return res;
}
