// 345. Reverse Vowels of a String
#include "common.h"

class Solution {
public:
    static bool isVowel(char c) {
        return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
               c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U';
    }

    // 只翻转字符串中元音字母的相对顺序
    string reverseVowels(string s) {
        // 收集所有元音到 r
        string r;
        for (char c : s) if (isVowel(c)) r.push_back(c);
        // 遇到元音则从 r 末尾弹出替换（栈式），非元音保持
        string out;
        int top = (int)r.size() - 1;
        for (char c : s) {
            if (isVowel(c)) out.push_back(r[top--]);
            else out.push_back(c);
        }
        return out;
    }
};
