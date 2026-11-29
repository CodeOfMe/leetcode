// 890. Find and Replace Pattern
#include "common.h"
class Solution {
public:
    vector<string> findAndReplacePattern(vector<string>& words, string pattern) {
        vector<string> res;
        for (string& w : words) {
            unordered_map<char, char> mp12, mp21;       // 双向字符映射
            bool match = true;
            for (size_t i = 0; i < pattern.size(); i++) {
                char c1 = w[i], c2 = pattern[i];
                if ((mp12.count(c1) && mp12[c1] != c2) ||
                    (mp21.count(c2) && mp21[c2] != c1)) { match = false; break; }  // 映射冲突
                mp12[c1] = c2; mp21[c2] = c1;
            }
            if (match) res.push_back(w);
        }
        return res;
    }
};
