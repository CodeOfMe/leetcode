// 1189. Maximum Number of Balloons
#include "common.h"
class Solution {
public:
    // 统计各关键字符出现次数，除以 "balloon" 中对应字符数量，取最小值
    int maxNumberOfBalloons(string text) {
        vector<int> cnt(26, 0);
        for (char c : text) cnt[c - 'a']++;
        // "ballo" 对应 'b','a','l','o' 在 "balloon" 中的次数：1,1,2,2
        int res = cnt['b' - 'a'];
        res = min(res, cnt['a' - 'a']);
        res = min(res, cnt['l' - 'a'] / 2);
        res = min(res, cnt['o' - 'a'] / 2);
        res = min(res, cnt['n' - 'a']);
        return res;
    }
};
