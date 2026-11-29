// 1009. Complement of Base 10 Integer
#include "common.h"
class Solution {
public:
    // 找覆盖 N 所有位的全 1 掩码 M，返回 N ^ M（对应 Python 递归 bitwiseComplement）
    int bitwiseComplement(int N) {
        if (N == 0) return 1;
        int M = 0, m = 0;
        while (!(M != 0 && M >= N)) {
            M += (1 << m);
            m += 1;
        }
        return N ^ M;
    }
};
