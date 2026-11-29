// 831. Masking Personal Information
#include "common.h"
class Solution {
public:
    string maskPII(string S) {
        // 邮箱：含 '@'
        if (S.find('@') != string::npos) {
            string s;
            for (char c : S) s += (char)tolower(c);
            int at = (int)s.find('@');
            return s[0] + string(5, '*') + s[at - 1] + "@" + s.substr(at + 1);
        }
        // 电话：仅提取数字
        string digits;
        for (char c : S) if (isdigit(c)) digits += c;
        int dn = (int)digits.size();
        string last4 = digits.substr(dn - 4);
        if (dn > 10) return "+" + string(dn - 10, '*') + "-***-***-" + last4;
        return "***-***-" + last4;
    }
};
