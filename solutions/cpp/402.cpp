// 402. Remove K Digits
#include "common.h"
class Solution {
public:
    string removeKdigits(string num, int k) {
        // 单调栈：若还能删(k>0)且栈顶比当前数字大就弹出栈顶，保证结果尽量小
        string out;
        for (char digit : num) {
            while (k > 0 && !out.empty() && out.back() > digit) {
                out.pop_back();
                k--;
            }
            out.push_back(digit);
        }
        // 若还有剩余 k，从末尾删掉
        if (k > 0) out.erase(out.size() - min((size_t)k, out.size()));
        // 去前导零，空则返回 "0"
        size_t start = out.find_first_not_of('0');
        if (start == string::npos) return "0";
        return out.substr(start);
    }
};
