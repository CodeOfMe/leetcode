// 816. Ambiguous Coordinates
#include "common.h"
class Solution {
public:
    // 合法整数：长度为 1，或长度大于 1 且首位不是 '0'
    bool properInt(const string &s) {
        return (s.size() > 1 && s[0] != '0') || s.size() == 1;
    }
    // 合法小数：末位不是 '.' 或 '0'，且整数部分（前 i 个字符）是合法整数
    bool properFloat(const string &s, int i) {
        return s.back() != '.' && s.back() != '0' && properInt(s.substr(0, i));
    }

    vector<string> ambiguousCoordinates(string S) {
        string s = S.substr(1, S.size() - 2); // 去掉首尾括号
        unordered_set<string> res;
        for (int i = 0; i < (int)s.size(); i++) {
            string n1 = s.substr(0, i + 1);
            string n2 = s.substr(i + 1);
            bool p1 = properInt(n1), p2 = properInt(n2);
            if (p1 && p2) res.insert("(" + n1 + ", " + n2 + ")");
            for (int j = 0; j < (int)n1.size(); j++) {
                for (int k = 0; k < (int)n2.size(); k++) {
                    string n1f = n1.substr(0, j + 1) + "." + n1.substr(j + 1);
                    string n2f = n2.substr(0, k + 1) + "." + n2.substr(k + 1);
                    bool p1f = properFloat(n1f, j + 1);
                    bool p2f = properFloat(n2f, k + 1);
                    if (p1f && p2f) res.insert("(" + n1f + ", " + n2f + ")");
                    if (p1f && p2)  res.insert("(" + n1f + ", " + n2 + ")");
                    if (p1 && p2f)  res.insert("(" + n1 + ", " + n2f + ")");
                }
            }
        }
        return vector<string>(res.begin(), res.end());
    }
};
