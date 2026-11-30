// 1002. Find Common Characters
#include "common.h"

class Solution {
public:
    vector<string> commonChars(vector<string>& A) {
        // cnt[k] = {该字母在所有字符串中的最小出现次数, 出现该字母的字符串数量}
        int minCnt[26], seenCnt[26];
        for (int i = 0; i < 26; i++) { minCnt[i] = INT_MAX; seenCnt[i] = 0; }

        for (auto& w : A) {
            int freq[26] = {0};
            for (char ch : w) freq[ch - 'a']++;
            for (int k = 0; k < 26; k++) {
                if (freq[k] > 0) {
                    minCnt[k] = min(minCnt[k], freq[k]); // 更新最小出现次数
                    seenCnt[k] += 1;                     // 记录出现过的字符串数
                }
            }
        }

        vector<string> res;
        if (!A.empty())
        for (int k = 0; k < 26; k++) {
            if (seenCnt[k] == (int)A.size()) {
                // 只出现在所有字符串中的字母，按最小频次加入结果
                for (int t = 0; t < minCnt[k]; t++) res.push_back(string(1, char('a' + k)));
            }
        }
        return res;
    }
};
