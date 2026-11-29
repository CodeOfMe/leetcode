// 187. Repeated DNA Sequences
#include "common.h"
class Solution {
public:
    // 滑动窗口统计每个长度 10 子串的出现次数，返回出现超过一次的
    vector<string> findRepeatedDnaSequences(string s) {
        unordered_map<string, int> cnt;
        vector<string> res;
        for (int i = 0; i + 10 <= (int)s.size(); i++) {
            string sub = s.substr(i, 10);
            if (++cnt[sub] == 2) res.push_back(sub);  // 恰好第二次时加入，天然去重
        }
        return res;
    }
};
