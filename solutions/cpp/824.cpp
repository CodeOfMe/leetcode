// 824. Goat Latin
#include "common.h"
class Solution {
    static bool isVowel(char c) {
        c = tolower((unsigned char)c);
        return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
    }
public:
    // 按空格分词：元音开头保留原词，辅音开头把首字母移到末尾；再加 "ma" 再加 (i+2) 个 'a'，空格连接。
    string toGoatLatin(string S) {
        vector<string> words;
        string cur;
        for (char c : S) {
            if (c == ' ') { if (!cur.empty()) words.push_back(cur); cur.clear(); }
            else cur.push_back(c);
        }
        if (!cur.empty()) words.push_back(cur);

        string out;
        for (int i = 0; i < (int)words.size(); i++) {
            if (i > 0) out.push_back(' ');
            const string& w = words[i];
            if (isVowel(w[0])) {
                out += w;
            } else {
                out += w.substr(1);
                out.push_back(w[0]);
            }
            out += "ma";
            out.append(i + 2, 'a');
        }
        return out;
    }
};
