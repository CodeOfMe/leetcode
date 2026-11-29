// 1044. Longest Duplicate Substring
#include "common.h"

class Solution {
    // 二分长度 + 滚动哈希（Rabin-Karp），与 Python 思路一致。
    // Python 用 mod 2^63-1；这里用 64 位无符号自然溢出（mod 2^64），
    // 是无固定大数语言里的等价写法，滚动公式与 Python 完全相同。
    // 返回是否存在长度为 L 的重复子串，命中则把起点写入 out。
    bool test(const string& S, int L, int& out) {
        unsigned long long p = 1;      // 26^L
        for (int i = 0; i < L; i++) p = p * 26;
        unsigned long long cur = 0;
        for (int i = 0; i < L; i++) cur = cur * 26 + (unsigned long long)(S[i] - 'a');
        unordered_set<unsigned long long> seen;
        seen.insert(cur);
        for (int i = L; i < (int)S.size(); i++) {
            // cur = cur*26 + A[i] - A[i-L]*26^L （无符号溢出即模 2^64）
            cur = cur * 26 + (unsigned long long)(S[i] - 'a')
                  - (unsigned long long)(S[i - L] - 'a') * p;
            if (seen.count(cur)) { out = i - L + 1; return true; }
            seen.insert(cur);
        }
        return false;
    }
public:
    string longestDupSubstring(string S) {
        int res = 0, lo = 0, hi = (int)S.size();
        while (lo < hi) {
            int mi = (lo + hi + 1) / 2;
            int pos = 0;
            if (test(S, mi, pos)) { lo = mi; res = pos; }
            else hi = mi - 1;
        }
        return S.substr(res, lo);
    }
};
