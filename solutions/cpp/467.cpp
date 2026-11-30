// 467. Unique Substrings in Wraparound String
#include "common.h"
class Solution {
public:
    // 统计每个字符作为结尾的最长缠绕子串长度，最后求和。
    // Python 的 (ord(j)-ord(i)) % 26 == 1 对负数取模非负，等价于 diff==1 或 diff==-25（z->a）。
    int findSubstringInWraproundString(string p) {
        vector<int> res(26, 0);
        // 初始化：出现过的字符至少为 1（对应 Python 的 {i:1 for i in p}）
        for (char c : p) res[c - 'a'] = 1;

        int l = 1;
        for (int i = 0; i + 1 < (int)p.size(); i++) {
            int diff = p[i + 1] - p[i];
            // 判断是否构成缠绕序列，并更新当前子串长度
            l = (diff == 1 || diff == -25) ? l + 1 : 1;
            // 更新结果数组中每个字符的最大子串长度
            res[p[i + 1] - 'a'] = max(res[p[i + 1] - 'a'], l);
        }

        return accumulate(res.begin(), res.end(), 0);
    }
};
