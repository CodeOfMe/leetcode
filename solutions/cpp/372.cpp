// 372. Super Pow
#include "common.h"
class Solution {
public:
    // 计算 a 的 b 次方对 1337 取模，b 是以数字数组给出的大指数。
    // 逐位处理：result = result^10 * a^digit (mod 1337)，避免直接构造超大指数。
    int modPow(long long base, int exp, int mod) {
        long long res = 1;
        base %= mod;
        while (exp > 0) {
            if (exp & 1) res = res * base % mod;
            base = base * base % mod;
            exp >>= 1;
        }
        return (int)res;
    }

    int superPow(int a, vector<int>& b) {
        int result = 1;
        for (int d : b) {
            // 每读入一位数字 d：result = result^10 * a^d (mod 1337)
            result = (int)((long long)modPow(result, 10, 1337) * modPow(a, d, 1337) % 1337);
        }
        return result;
    }
};
