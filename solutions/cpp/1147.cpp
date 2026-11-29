// 1147. Longest Chunked Palindrome Decomposition
#include "common.h"
class Solution {
public:
    int longestDecomposition(string S) {
        int res = 0;
        string l, r; // 左右子串
        int n = S.size();
        for (int i = 0; i < n; i++) {
            l += S[i];          // l += i
            r = S[n - 1 - i] + r; // r = j + r（j 来自 reversed(S)）
            if (l == r) {       // 找到回文分割点
                res += 1;
                l = ""; r = ""; // 清空，准备下次比较
            }
        }
        return res;
    }
};
