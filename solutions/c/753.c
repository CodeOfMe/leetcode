// 753. Cracking the Safe
#include "common.h"

// 贪心构造 de Bruijn 序列：s 初始为 n-1 个 '0'，D 为 '9876543210' 的最后 k 个字符。
// 迭代 k^n 次，每次选 D 中第一个使新后缀 (s+d)[-n:] 尚未出现在 s 中的数字 d 追加。
static bool suffix_in_s(const char* s, int len, int n, const char* tail, char d) {
    // 候选后缀 = s 的最后 n-1 个字符(tail) + d，检查它是否作为子串出现在 s 中
    for (int pos = 0; pos + n <= len; pos++) {
        bool match = true;
        for (int j = 0; j < n - 1; j++) {
            if (s[pos + j] != tail[j]) { match = false; break; }
        }
        if (match && s[pos + n - 1] == d) return true;
    }
    return false;
}

char* crackSafe(int n, int k) {
    int total = 1;
    for (int i = 0; i < n; i++) total *= k; // k^n
    char* s = (char*)malloc((n - 1) + total + 2);
    int len = 0;
    for (int i = 0; i < n - 1; i++) s[len++] = '0';

    char D[10];
    for (int i = 0; i < k; i++) D[i] = "9876543210"[10 - k + i];

    for (int iter = 0; iter < total; iter++) {
        char chosen = '0';
        for (int di = 0; di < k; di++) {
            char d = D[di];
            const char* tail = s + (len - (n - 1)); // s 的最后 n-1 个字符
            if (!suffix_in_s(s, len, n, tail, d)) { chosen = d; break; }
        }
        s[len++] = chosen;
    }
    s[len] = '\0';
    return s;
}
