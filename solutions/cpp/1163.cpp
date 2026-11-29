// 1163. Last Substring in Lexicographical Order
#include "common.h"
class Solution {
public:
    string lastSubstring(string s) {
        // 忠实还原 Python：对所有后缀取字典序最大者。
        // 最大后缀的首字符必为全局最大字符，故只在等于该字符的位置比较后缀。
        int n = (int)s.size();
        char maxc = *max_element(s.begin(), s.end());
        int best = 0;
        for (int i = 1; i < n; i++) {
            if (s[i] == maxc && s.compare(i, string::npos, s, best) > 0) best = i;
        }
        return s.substr(best);
    }
};
