// 67. Add Binary
#include "common.h"
class Solution {
public:
    string addBinary(string a, string b) {
        // 从右往左逐位相加并记录进位
        string res;
        int i = a.size() - 1, j = b.size() - 1, carry = 0;
        while (i >= 0 || j >= 0 || carry) {
            int x = i >= 0 ? a[i--] - '0' : 0;
            int y = j >= 0 ? b[j--] - '0' : 0;
            int s = x + y + carry;
            res.push_back('0' + (s % 2));
            carry = s / 2;
        }
        reverse(res.begin(), res.end());
        return res;
    }
};
