// 233. Number of Digit One
#include "common.h"
class Solution {
public:
    // 逐位统计 1 出现的次数，内部用 long long 避免中间累乘溢出
    int countDigitOne(int n) {
        if (n <= 0) return 0;  // 输入小于等于 0 直接返回 0
        long long q = n, x = 1, ans = 0;
        while (q > 0) {
            int digit = (int)(q % 10);  // 当前位的数字
            q /= 10;                    // 去掉末尾数字

            ans += q * x;               // 低位贡献

            if (digit == 1)
                ans += n % x + 1;       // 当前位为 1
            else if (digit > 1)
                ans += x;               // 当前位大于 1

            x *= 10;                    // 进到下一位
        }
        return (int)ans;
    }
};
