// 779. K-th Symbol in Grammar
#include "common.h"
class Solution {
public:
    // 递归：第 N 行第 K 个由上一层对应位置异或得到。
    int kthGrammar(int n, int k) {
        if (n > 1) {
            return kthGrammar(n - 1, (k + 1) / 2) ^ ((k - 1) % 2);
        }
        return 0;
    }
};
