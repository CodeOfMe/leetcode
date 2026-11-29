// 953. Verifying an Alien Dictionary
#include "common.h"
class Solution {
public:
    bool isAlienSorted(vector<string>& words, string order) {
        int ind[256];
        for (int i = 0; i < 26; i++) ind[(unsigned char)order[i]] = i;
        for (int w = 0; w + 1 < (int)words.size(); w++) {
            const string& a = words[w];
            const string& b = words[w + 1];
            int la = a.size(), lb = b.size();
            if (la > lb && a.compare(0, lb, b) == 0) return false; // 短词是长词前缀
            for (int k = 0; k < la && k < lb; k++) {
                int x = ind[(unsigned char)a[k]], y = ind[(unsigned char)b[k]];
                if (x < y) break;
                else if (x > y) return false;
            }
        }
        return true;
    }
};
