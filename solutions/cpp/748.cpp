// 748. Shortest Completing Word
#include "common.h"
class Solution {
public:
    string shortestCompletingWord(string licensePlate, vector<string>& words) {
        // 统计 licensePlate 的小写字母频率（过滤非字母）
        int need[26] = {0};
        for (char c : licensePlate)
            if (isalpha(c)) need[tolower(c) - 'a']++;

        string best;
        int bestLen = INT_MAX;
        for (const string& word : words) {
            int cnt[26] = {0};
            for (char c : word)
                if (isalpha(c)) cnt[tolower(c) - 'a']++;
            // 判断 cnt 是否覆盖 need 中所有字母且数量足够
            bool ok = true;
            for (int i = 0; i < 26; i++)
                if (need[i] > cnt[i]) { ok = false; break; }
            if (ok && (int)word.size() < bestLen) { best = word; bestLen = word.size(); }
        }
        return best;
    }
};
