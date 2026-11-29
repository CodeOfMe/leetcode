// 761. Special Binary String
#include "common.h"
class Solution {
public:
    string makeLargestSpecial(string s) {
        // 特殊串递归构造：扫描 s，count 归零处切出一个 "1...0" 子串，
        // 递归处理其内部，得到 '1' + 内部最大值 + '0'；最后升序排序再反转拼接。
        vector<string> res;
        int count = 0, i = 0;
        for (int j = 0; j < (int)s.size(); j++) {
            count += (s[j] == '1') ? 1 : -1;
            if (count == 0) {
                res.push_back('1' + makeLargestSpecial(s.substr(i + 1, j - i - 1)) + '0');
                i = j + 1;
            }
        }
        // 升序排序后反转（即降序）拼接，得到最大值
        sort(res.begin(), res.end());
        reverse(res.begin(), res.end());
        string out;
        for (const string& p : res) out += p;
        return out;
    }
};
