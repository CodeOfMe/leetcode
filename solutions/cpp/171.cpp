// 171. Excel Sheet Column Number
#include "common.h"

class Solution {
public:
    // 将 Excel 列标题转换为对应数字：'A'->1, 'Z'->26, 'AA'->27 ...
    // 正向遍历 res = res*26 + (char-'A'+1)，等价于 Python 按权重累加。
    int titleToNumber(string s) {
        int res = 0;
        for (char c : s) res = res * 26 + (c - 'A' + 1);
        return res;
    }
};
