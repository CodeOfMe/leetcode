// 922. Sort Array By Parity II
#include "common.h"
class Solution {
public:
    vector<int> sortArrayByParityII(vector<int>& A) {
        // 分离出偶数和奇数列表
        vector<int> even, odd;
        for (int a : A) { if (a % 2 == 0) even.push_back(a); else odd.push_back(a); }
        vector<int> res(A.size());
        // 索引偶取偶数、索引奇取奇数，均从末尾弹出（对齐 Python pop()）
        for (int i = 0; i < (int)A.size(); i++) {
            if (i % 2 == 0) { res[i] = even.back(); even.pop_back(); }
            else { res[i] = odd.back(); odd.pop_back(); }
        }
        return res;
    }
};
