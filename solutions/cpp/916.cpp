// 916. Word Subsets
#include "common.h"

class Solution {
public:
    vector<string> wordSubsets(vector<string>& A, vector<string>& B) {
        // 先求 B 中每个字母在所有单词里出现次数的最大值
        vector<int> need(26, 0);
        for (string& b : B) {
            vector<int> bc(26, 0);
            for (char c : b) bc[c - 'a']++;
            for (int k = 0; k < 26; k++) need[k] = max(need[k], bc[k]);
        }
        vector<string> res;
        for (string& a : A) {
            vector<int> ac(26, 0);
            for (char c : a) ac[c - 'a']++;
            bool ok = true;
            for (int k = 0; k < 26; k++) if (ac[k] < need[k]) { ok = false; break; }
            if (ok) res.push_back(a);
        }
        return res;
    }
};
