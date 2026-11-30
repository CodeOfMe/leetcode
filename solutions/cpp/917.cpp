// 917. Reverse Only Letters
#include "common.h"
#include <cctype>

class Solution {
public:
    string reverseOnlyLetters(string S) {
        // 先筛出所有字母，再遍历原串，字母位置倒序回填
        string letters;
        for (char c : S) if (isalpha((unsigned char)c)) letters += c;
        int p = (int)letters.size() - 1;
        for (char& c : S) {
            if (isalpha((unsigned char)c)) c = letters[p--];
        }
        return S;
    }
};
