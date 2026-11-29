// 43. Multiply Strings
#include "common.h"
class Solution {
public:
    string multiply(string num1, string num2) {
        // Python 版依赖任意精度整数。C++ 用逐位竖式乘法忠实还原乘积结果。
        int len1 = (int)num1.size(), len2 = (int)num2.size();
        vector<int> digits(len1 + len2, 0); // 结果位数不超过 len1 + len2
        for (int i = len1 - 1; i >= 0; i--) {
            for (int j = len2 - 1; j >= 0; j--) {
                int mul = (num1[i] - '0') * (num2[j] - '0');
                int p1 = i + j, p2 = i + j + 1;
                int sum = mul + digits[p2];
                digits[p2] = sum % 10;
                digits[p1] += sum / 10;
            }
        }
        int k = 0;
        while (k < len1 + len2 - 1 && digits[k] == 0) k++; // 去掉前导零
        string res;
        for (int i = k; i < len1 + len2; i++) res.push_back((char)(digits[i] + '0'));
        return res;
    }
};
