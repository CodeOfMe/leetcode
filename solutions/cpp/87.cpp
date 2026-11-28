// 87. Scramble String
#include "common.h"
class Solution {
public:
    // 判断 s1、s2 是否为扰动（搅乱）字符串
    bool isScramble(string s1, string s2) {
        int n = (int)s1.size(), m = (int)s2.size();
        if (n != m) return false;
        return scramble(s1, s2);
    }

private:
    bool scramble(const string& s1, const string& s2) {
        int n = (int)s1.size();
        if (n == 0) return true;
        if (n == 1) return s1[0] == s2[0];
        if (s1 == s2) return true;

        // 字符频次相同（等价于排序后相等），否则不可能是扰动串
        int cnt[256] = {0};
        for (int i = 0; i < n; i++) {
            cnt[(unsigned char)s1[i]]++;
            cnt[(unsigned char)s2[i]]--;
        }
        for (int c = 0; c < 256; c++)
            if (cnt[c] != 0) return false;

        for (int i = 1; i < n; i++) {
            // 不交换：s1 前 i 对 s2 前 i，后段对后段
            if (scramble(s1.substr(0, i), s2.substr(0, i)) &&
                scramble(s1.substr(i), s2.substr(i)))
                return true;
            // 交换：s1 前 i 对 s2 后 i，s1 后段对 s2 前段
            if (scramble(s1.substr(0, i), s2.substr(n - i)) &&
                scramble(s1.substr(i), s2.substr(0, n - i)))
                return true;
        }
        return false;
    }
};
