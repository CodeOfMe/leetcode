// 1006. Clumsy Factorial
#include "common.h"

class Solution {
public:
    // 根据 N 的值计算笨拙阶乘运算序列的结果
    int clumsy(int N) {
        if (N <= 2) return N;        // N 小于等于 2，直接返回 N
        else if (N <= 4) return N + 3; // N 小于等于 4，返回 N+3
        else if (N % 4 == 0) return N + 1; // 能被 4 整除，返回 N+1
        else if (N % 4 <= 2) return N + 2; // 余数小于等于 2，返回 N+2
        else return N - 1;           // 其他情况返回 N-1
    }
};
