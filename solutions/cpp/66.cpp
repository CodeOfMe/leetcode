// 66. Plus One
#include "common.h"
class Solution {
public:
    vector<int> plusOne(vector<int>& digits) {
        // 从末位加 1，逐位进位；若仍进位在头部补 1
        int carry = 1;
        for (int i = (int)digits.size() - 1; i >= 0 && carry; i--) {
            int sum = digits[i] + carry;
            digits[i] = sum % 10;
            carry = sum / 10;
        }
        if (carry) digits.insert(digits.begin(), 1);
        return digits;
    }
};
