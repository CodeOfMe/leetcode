// 906. Super Palindromes
#include "common.h"

// 判断 v 的十进制表示是否为回文
static int is_pal(long long v) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%lld", v);
    int len = (int)strlen(buf);
    for (int i = 0; i < len / 2; i++)
        if (buf[i] != buf[len - 1 - i]) return 0;
    return 1;
}

// 十进制位数（v >= 1）
static int digits(long long v) {
    int d = 0;
    while (v) { d++; v /= 10; }
    return d;
}

// 由根 i 构造回文：odd=0 得 x + reverse(x)；odd=1 得 x + reverse(x 去掉末位)
static long long build_pal(long long i, int odd) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%lld", i);
    int len = (int)strlen(buf);
    char out[64];
    int k = 0;
    for (int t = 0; t < len; t++) out[k++] = buf[t];
    int start = odd ? len - 2 : len - 1;
    for (int t = start; t >= 0; t--) out[k++] = buf[t];
    out[k] = 0;
    return strtoll(out, NULL, 10);
}

int superpalindromesInRange(char* left, char* right) {
    long long L = strtoll(left, NULL, 10);
    long long R = strtoll(right, NULL, 10);

    // 计算左右边界的平方根并取整
    long long left_sqrt = (long long)floor(sqrt((double)L));
    long long right_sqrt = (long long)ceil(sqrt((double)R));

    // 根据平方根的位数与奇偶性，确定回文根的位数范围
    int n1 = digits(left_sqrt), n2 = digits(right_sqrt);
    n1 = (n1 % 2 == 0) ? n1 / 2 : n1 / 2 + 1;
    n2 = (n2 % 2 == 0) ? n2 / 2 : n2 / 2 + 1;

    // 回文根的起始与结束值：start = 10^(n1-1)，end = 10^n2
    long long start = 1; for (int t = 0; t < n1 - 1; t++) start *= 10;
    long long end = 1;   for (int t = 0; t < n2; t++) end *= 10;

    int ans = 0;
    for (long long i = start; i < end; i++) {
        long long num1 = build_pal(i, 0);
        long long num2 = (digits(i) % 2 == 1) ? build_pal(i, 1) : 0;
        long long nums[2] = {num1, num2};
        for (int t = 0; t < 2; t++) {
            long long num = nums[t];
            if (num == 0) continue;
            // num > 1e9 时 num*num > 1e18 >= R，必不落在 [L,R]，跳过避免溢出
            if (num > 1000000000LL) continue;
            long long cand = num * num;
            if (L <= cand && cand <= R && is_pal(cand)) ans++;
        }
    }
    return ans;
}
