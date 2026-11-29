// 7. Reverse Integer
#include "common.h"
class Solution {
public:
    int reverse(int x) {
        // 用 64 位保存反转结果，避免反转过程中溢出 32 位
        long long sign = x < 0 ? -1 : 1;
        long long ax = sign * (long long)x;  // 先取绝对值，负号最后再乘回去

        long long rev = 0;
        while (ax > 0) {
            rev = rev * 10 + ax % 10;  // 逐位反转
            ax /= 10;
        }
        long long reversedX = sign * rev;

        // 检查反转后的整数值是否在 32 位有符号整数范围内
        return (reversedX >= -2147483648LL && reversedX <= 2147483647LL) ? (int)reversedX : 0;
    }
};
