// 504. Base 7
#include "common.h"
class Solution {
public:
    string convertToBase7(int num) {
        // 前导：正数空、零为 "0"、负数加负号；随后取绝对值循环取模 7。
        string lead;
        if (num > 0) lead = "";
        else if (num == 0) lead = "0";
        else lead = "-";

        int n = abs(num);
        vector<int> res;
        while (n) {
            res.push_back(n % 7);
            n /= 7;
        }
        string out = lead;
        for (int i = (int)res.size() - 1; i >= 0; i--) out += char('0' + res[i]);
        return out;
    }
};
