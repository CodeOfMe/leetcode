// 712. Minimum ASCII Delete Sum for Two Strings
#include "common.h"
class Solution {
public:
    int minimumDeleteSum(string s1, string s2) {
        int l1 = s1.size() + 1, l2 = s2.size() + 1;
        vector<vector<int>> d(l1, vector<int>(l2, 0));
        for (int i = 1; i < l1; i++) {
            for (int j = 1; j < l2; j++) {
                int c1 = (unsigned char)s1[i - 1], c2 = (unsigned char)s2[j - 1];
                if (s1[i - 1] == s2[j - 1]) {
                    d[i][j] = d[i - 1][j - 1];
                } else {
                    d[i][j] = min({d[i - 1][j] + c1, d[i][j - 1] + c2, d[i - 1][j - 1] + c1 + c2});
                }
            }
        }
        return d[l1 - 1][l2 - 1];
    }
};
