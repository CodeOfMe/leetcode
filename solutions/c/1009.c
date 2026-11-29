// 1009. Complement of Base 10 Integer
#include "common.h"

// 求二进制补数：找到覆盖 N 所有位的全 1 掩码 M，返回 N ^ M。
// 对应 Python 递归 bitwiseComplement(N, M=0, m=0)。
int bitwiseComplement(int N) {
    if (N == 0) return 1;
    int M = 0, m = 0;
    // 不断累加 2^m 直到 M >= N 且 M 非零
    while (!(M != 0 && M >= N)) {
        M += (1 << m);
        m += 1;
    }
    return N ^ M;
}
