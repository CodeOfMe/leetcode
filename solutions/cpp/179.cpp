// 179. Largest Number
#include "common.h"
class Solution {
public:
    // 转成字符串后按 "a+b" 与 "b+a" 的字典序排序（降序拼接），最后去前导零
    string largestNumber(vector<int>& nums) {
        vector<string> s;
        for (int x : nums) s.push_back(to_string(x));
        sort(s.begin(), s.end(), [](const string& a, const string& b) {
            return a + b > b + a;
        });
        string res;
        for (auto& x : s) res += x;
        // 去掉前导零（全零时保留一个 '0'）
        size_t p = 0;
        while (p + 1 < res.size() && res[p] == '0') p++;
        return res.substr(p);
    }
};
