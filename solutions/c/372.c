// 372. Super Pow
#include "common.h"

// 计算 a 的 b 次方对 1337 取模，b 是以数字数组给出的大指数。
// 逐位处理：result = result^10 * a^digit (mod 1337)，避免直接构造超大指数。
static int mod_pow(int base, int exp, int mod) {
    int res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) res = (int)((long long)res * base % mod);
        base = (int)((long long)base * base % mod);
        exp >>= 1;
    }
    return res;
}

int superPow(int a, int* b, int bSize) {
    int result = 1;
    for (int i = 0; i < bSize; i++) {
        // 每读入一位数字 d：result = result^10 * a^d (mod 1337)
        result = (int)((long long)mod_pow(result, 10, 1337) * mod_pow(a, b[i], 1337) % 1337);
    }
    return result;
}
