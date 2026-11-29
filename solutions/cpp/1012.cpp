// 1012. Numbers With Repeated Digits
#include "common.h"
class Solution {
public:
    // 判断 n 十进制是否含重复数字
    bool has_repeated(int n) {
        vector<int> cnt(10, 0);
        if (n == 0) return false;
        while (n > 0) {
            int d = n % 10;
            if (++cnt[d] > 1) return true;
            n /= 10;
        }
        return false;
    }
    // 排列数 P(n,k)
    int permutation(int n, int k) {
        int prod = 1;
        for (int i = 0; i < k; i++) prod *= (n - i);
        return prod;
    }
    // 恰好 n 位无重复数字（不以 0 开头）的个数，n>=1
    int n_digit_no_repeat(int n) {
        if (n == 1) return 9;
        return 9 * permutation(9, n - 1);
    }
    int numDupDigitsAtMostN(int N) {
        string N_str = to_string(N);
        int n_digit = N_str.size();
        vector<int> digits(n_digit);
        for (int i = 0; i < n_digit; i++) digits[i] = N_str[i] - '0';
        int result = N - 1; // 初始：小于 N 的非重复数个数
        for (int i = 1; i < n_digit; i++) result -= n_digit_no_repeat(i);
        int prefix = 0;
        for (int i = 0; i < n_digit; i++) {
            int start = (i == 0 && digits[i] > 0) ? 1 : 0;
            for (int j = start; j < digits[i]; j++) {
                if (has_repeated(prefix * 10 + j)) continue;
                result -= permutation(9 - i, n_digit - 1 - i);
            }
            prefix = prefix * 10 + digits[i];
        }
        return result + (has_repeated(N) ? 1 : 0);
    }
};
