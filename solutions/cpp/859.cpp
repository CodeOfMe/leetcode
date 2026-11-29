// 859. Buddy Strings
#include "common.h"
class Solution {
public:
    // 判断能否交换 s 中的两个字符使 s 与 goal 相同
    bool buddyStrings(string A, string B) {
        if (A.size() != B.size()) return false; // 长度不等
        unordered_set<char> st(A.begin(), A.end());
        bool has_duplicate = (int)st.size() < (int)A.size(); // 是否有重复字符
        vector<pair<char, char>> diff;
        for (int i = 0; i < (int)A.size(); i++)
            if (A[i] != B[i]) diff.push_back({A[i], B[i]});
        // 恰两处不同且可互换，或完全相同且有重复字符
        if (diff.size() == 2) return diff[0].first == diff[1].second && diff[0].second == diff[1].first;
        if (diff.empty()) return has_duplicate;
        return false;
    }
};
