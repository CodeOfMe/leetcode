// 905. Sort Array By Parity
#include "common.h"
class Solution {
public:
    // 先放所有偶数，再放所有奇数，返回新数组。
    vector<int> sortArrayByParity(vector<int>& A) {
        vector<int> res;
        for (int a : A) if (a % 2 == 0) res.push_back(a);   // 偶数在前
        for (int a : A) if (a % 2 != 0) res.push_back(a);   // 奇数在后
        return res;
    }
};
