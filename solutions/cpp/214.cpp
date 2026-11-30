// 214. Shortest Palindrome
#include "common.h"
class Solution {
public:
    string shortestPalindrome(string s) {
        int n = (int)s.size();
        string pre;
        // Python: for i in range(1, len(s)//2 + 2)
        int maxI = n / 2 + 1;
        for (int i = 1; i <= maxI; i++) {
            int plen = min(i, n); // len(s[:i]) = min(i, n)
            // s[:i][::-1][j] = s[plen-1-j]
            // 分支1: s[i-1:].startswith(s[:i][::-1])
            bool ok = false;
            int pos = i - 1;
            if (pos >= 0 && n - pos >= plen) {
                ok = true;
                for (int j = 0; j < plen; j++)
                    if (s[pos + j] != s[plen - 1 - j]) { ok = false; break; }
            }
            if (ok) {
                pre = revSuffix(s, 2 * i - 1);
            } else {
                ok = false;
                pos = i;
                if (n - pos >= plen) {
                    ok = true;
                    for (int j = 0; j < plen; j++)
                        if (s[pos + j] != s[plen - 1 - j]) { ok = false; break; }
                }
                if (ok) pre = revSuffix(s, 2 * i);
            }
        }
        return pre + s;
    }

private:
    // 模拟 s[k:][::-1]，k 越界返回空串
    string revSuffix(const string& s, int k) {
        int n = (int)s.size();
        if (k >= n) return "";
        string out;
        for (int t = n - 1; t >= k; t--) out.push_back(s[t]);
        return out;
    }
};
