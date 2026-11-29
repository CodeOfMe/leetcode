// 1147. Longest Chunked Palindrome Decomposition
#include "common.h"

// 双指针：l 从前往后累积，r 从后往前累积。
// 当 l == r 时找到一个回文分割块，计数并清空。
int longestDecomposition(char* S) {
    int n = strlen(S);
    int res = 0;
    // 用两个缓冲区累积左右子串
    char* l = (char*)malloc(n + 1);
    char* r = (char*)malloc(n + 1);
    int ln = 0, rn = 0;
    for (int i = 0; i < n; i++) {
        l[ln++] = S[i];                       // l += S[i]
        r[rn++] = S[n - 1 - i];               // r 前插 S[n-1-i]（等价于 r = c + r）
        // 比较 l[0..ln] 与 r 逆序（r 存的是从后往前的字符，需反向比较）
        bool eq = true;
        for (int k = 0; k < ln; k++) {
            if (l[k] != r[ln - 1 - k]) { eq = false; break; }
        }
        if (eq) {
            res += 1;
            ln = 0; rn = 0; // 清空，准备下次比较
        }
    }
    free(l); free(r);
    return res;
}
