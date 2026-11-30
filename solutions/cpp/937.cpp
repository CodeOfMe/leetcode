// 937. Reorder Log Files
#include "common.h"

class Solution {
public:
    vector<string> reorderLogFiles(vector<string>& logs) {
        vector<string> letter, digit;
        for (string& l : logs) {
            size_t sp = l.find(' ');
            if (isalpha((unsigned char)l[sp + 1])) letter.push_back(l);
            else digit.push_back(l);
        }
        // 按 (空格后的内容, 标识符) 排序，对应 Python 的 key=(x[sp:], x[:sp])
        sort(letter.begin(), letter.end(), [](const string& x, const string& y) {
            size_t sx = x.find(' '), sy = y.find(' ');
            string kx1 = x.substr(sx), ky1 = y.substr(sy);
            if (kx1 != ky1) return kx1 < ky1;
            return x.substr(0, sx) < y.substr(0, sy);
        });
        letter.insert(letter.end(), digit.begin(), digit.end());
        return letter;
    }
};
