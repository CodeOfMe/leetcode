// 482. License Key Formatting
#include "common.h"
class Solution {
public:
    // 去掉 '-'，转大写并反转，再每 K 个字符插入 '-'，最后再反转回来
    string licenseKeyFormatting(string S, int K) {
        string t;
        for (char c : S) {
            if (c != '-') {
                if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
                t.push_back(c);
            }
        }
        reverse(t.begin(), t.end()); // 对应 Python 的 [::-1]
        string out;
        for (int i = 0; i < (int)t.size(); i += K) {
            if (i) out.push_back('-');
            out += t.substr(i, K);
        }
        reverse(out.begin(), out.end());
        return out;
    }
};
