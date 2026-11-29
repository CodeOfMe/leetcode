// 893. Groups of Special-Equivalent Strings
#include "common.h"
class Solution {
public:
    int numSpecialEquivGroups(vector<string>& A) {
        set<string> seen;                               // 去重各组的规范键
        for (string& s : A) {
            string even, odd;
            for (int i = 0; i < (int)s.size(); i += 2) even += s[i];  // 偶数位
            for (int i = 1; i < (int)s.size(); i += 2) odd += s[i];   // 奇数位
            sort(even.begin(), even.end());
            sort(odd.begin(), odd.end());
            seen.insert(even + odd);
        }
        return (int)seen.size();
    }
};
