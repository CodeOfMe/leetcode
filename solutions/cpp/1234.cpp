// 1234. Balanced String
#include "common.h"
class Solution {
    int idx(char c) { if (c=='Q') return 0; if (c=='W') return 1; if (c=='E') return 2; return 3; }
public:
    int balancedString(string s) {
        int n = s.size();
        int total[4] = {0, 0, 0, 0}, cnt[4];
        for (char c : s) total[idx(c)]++;
        for (int c = 0; c < 4; c++) { int v = total[c] - n / 4; cnt[c] = v > 0 ? v : 0; }
        int res = n, i = 0;
        for (int j = 0; j < n; j++) {
            cnt[idx(s[j])]--;
            while (i < n && cnt[idx(s[i])] < 0) { cnt[idx(s[i])]++; i++; }
            if (cnt[0] <= 0 && cnt[1] <= 0 && cnt[2] <= 0 && cnt[3] <= 0)
                res = min(res, j - i + 1);
        }
        return res;
    }
};
