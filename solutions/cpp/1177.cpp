// 1177. Can Make Palindrome from Substring
#include "common.h"
class Solution {
public:
    // 前缀异或掩码：pref[i] 第 c 位表示 s[0..i) 中字符 c 出现次数的奇偶。
    // 子串 [i,j] 内出现奇数次的字符数 = __builtin_popcount(pref[i]^pref[j+1])。
    // 与 Python 版一致：奇数个数 - 2*k <= 1 即可变成回文。
    vector<bool> canMakePaliQueries(string s, vector<vector<int>>& queries) {
        int n = (int)s.size();
        vector<unsigned> pref(n + 1, 0);
        for (int i = 0; i < n; i++)
            pref[i + 1] = pref[i] ^ (1u << (s[i] - 'a'));
        vector<bool> res;
        for (auto& q : queries) {
            int i = q[0], j = q[1], k = q[2];
            int odd = __builtin_popcount(pref[i] ^ pref[j + 1]);
            res.push_back(odd - k * 2 <= 1);
        }
        return res;
    }
};
