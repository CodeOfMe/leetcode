// 520. Detect Capital
#include "common.h"
class Solution {
public:
    // 检查单词的大写使用是否正确：首字母大写且其余全小写，或全大写，或全小写。
    bool detectCapitalUse(string word) {
        int n = (int)word.size();
        bool allUpper = true, allLower = true;
        for (int i = 0; i < n; i++) {
            if (!isupper((unsigned char)word[i])) allUpper = false;
            if (!islower((unsigned char)word[i])) allLower = false;
        }
        // 首字母大写且其余全小写
        bool firstUpperRestLower = isupper((unsigned char)word[0]);
        for (int i = 1; i < n; i++)
            if (!islower((unsigned char)word[i])) { firstUpperRestLower = false; break; }

        return firstUpperRestLower || allUpper || allLower;
    }
};
