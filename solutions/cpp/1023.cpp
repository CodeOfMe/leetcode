// 1023. Camelcase Matching
#include "common.h"
class Solution {
public:
    // 双指针：query 字符依次匹配 pattern，匹配上前进；
    // 没匹配上却是大写字母说明多出大写，置 j 越界标记不可能。
    vector<bool> camelMatch(vector<string>& queries, string pattern) {
        vector<bool> res;
        int plen = (int)pattern.size();
        for (string& w : queries) {
            int j = 0;
            for (char c : w) {
                if (j < plen && c == pattern[j]) {
                    j += 1;
                } else if (c >= 'A' && c <= 'Z') {
                    j = plen + 1;
                }
            }
            res.push_back(j == plen);
        }
        return res;
    }
};
