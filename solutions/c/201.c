// 201. Bitwise AND of Numbers Range
#include "common.h"

// 接受两个整数 m 和 n，返回它们之间所有整数的按位与结果
int rangeBitwiseAnd(int m, int n) {
    // 计数器 i 记录右移次数
    int i = 0;
    // 当 m 和 n 不相等时循环，不断右移找公共前缀
    while (m != n) {
        m >>= 1;
        n >>= 1;
        i += 1;
    }
    // 返回 m 左移 i 位的结果，即为按位与结果
    return m << i;
}
