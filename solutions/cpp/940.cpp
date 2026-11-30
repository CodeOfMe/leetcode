// 940. Distinct Subsequences II
#include "common.h"
class Solution {
public:
    int distinctSubseqII(string s) {
        const long long MOD = 1000000007LL;
        long long res = 0;
        unordered_map<char, long long> end;   // 每个字符上次出现时的结果
        for (char c : s) {
            long long e = end.count(c) ? end[c] : 0;
            long long newRes = ((res * 2 + 1 - e) % MOD + MOD) % MOD;  // 非负取模
            long long newEnd = res + 1;
            res = newRes;
            end[c] = newEnd;
        }
        return (int)(res % MOD);
    }
};
