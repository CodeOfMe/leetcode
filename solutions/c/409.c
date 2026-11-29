// 409. Longest Palindrome
#include "common.h"

// 统计每个字符出现次数，按 Python 版思路：偶数次全部计入，奇数次的部分单独处理
int longestPalindrome(char* s) {
    int cnt[256];
    for (int i = 0; i < 256; i++) cnt[i] = 0;
    for (char* p = s; *p; p++) cnt[(unsigned char)*p]++;

    int even = 0;          // 偶数次字符的总数
    int odd_big[256], ob = 0; // 奇数次且大于 1 的字符次数列表
    int odd_small = 0;     // 只出现一次的字符个数
    for (int i = 0; i < 256; i++) {
        int v = cnt[i];
        if (v == 0) continue;
        if (v % 2 == 0) even += v;
        else if (v > 1) odd_big[ob++] = v;
        else odd_small++;
    }

    int out = even;
    if (ob == 1) {
        out += odd_big[0];
    } else {
        int sum = 0;
        for (int i = 0; i < ob; i++) sum += odd_big[i];
        out += sum - ob + 1;
        if (odd_small == 0 && ob == 0) out -= 1;
    }
    return out;
}
