// 1006. Clumsy Factorial
#include "common.h"

// 根据 N 的值计算笨拙阶乘运算序列的结果
int clumsy(int N) {
    if (N <= 2) {
        // 当 N 小于等于 2 时，直接返回 N
        return N;
    } else if (N <= 4) {
        // 当 N 小于等于 4 时，根据具体值返回不同结果
        return N + 3;
    } else if (N % 4 == 0) {
        // 当 N 能被 4 整除时，返回 N+1
        return N + 1;
    } else if (N % 4 <= 2) {
        // 当 N 除以 4 的余数小于等于 2 时，返回 N+2
        return N + 2;
    } else {
        // 其他情况返回 N-1
        return N - 1;
    }
}
