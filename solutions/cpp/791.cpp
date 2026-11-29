// 791. Custom Sort String
#include "common.h"
class Solution {
public:
    // 按 S 给出的顺序重排 T；T 中不在 S 里的字符任意顺序附加在末尾
    string customSortString(string S, string T) {
        unordered_map<char, int> c;                 // 统计 T 中每个字符出现次数
        for (char ch : T) c[ch]++;
        unordered_set<char> t(T.begin(), T.end());
        unordered_set<char> t2(S.begin(), S.end());
        unordered_set<char> used;

        string res;
        // 按 S 中字符顺序输出（去重：同一字符只输出一次）
        for (char ch : S)
            if (t.count(ch) && !used.count(ch)) { used.insert(ch); res += string(c[ch], ch); }
        // 附加 T 中未出现在 S 里的字符
        for (auto& ch : t)
            if (!t2.count(ch)) res += string(c[ch], ch);
        return res;
    }
};
