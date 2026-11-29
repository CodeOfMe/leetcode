// 1160. Find Words That Can Be Formed with Characters
#include "common.h"
class Solution {
public:
    int countCharacters(vector<string>& words, string chars) {
        int cc[26] = {0};
        for (char c : chars) cc[c - 'a']++;
        int total = 0;
        for (string& w : words) {
            int wc[26] = {0};
            for (char c : w) wc[c - 'a']++;
            bool ok = true;
            for (int k = 0; k < 26; k++) if (wc[k] > cc[k]) { ok = false; break; }
            if (ok) total += (int)w.size();
        }
        return total;
    }
};
