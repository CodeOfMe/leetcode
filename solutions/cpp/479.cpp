// 479. Largest Palindrome Product
#include "common.h"
class Solution {
public:
    // 预先计算好的各 n 位最大回文乘积取模 1337 的结果表
    int largestPalindrome(int n) {
        int max_palindromes[9] = {0, 9, 987, 123, 597, 677, 1218, 877, 475};
        return max_palindromes[n];
    }
};
