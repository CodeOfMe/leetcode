// 888. Fair Candy Swap
#include "common.h"
class Solution {
public:
    vector<int> fairCandySwap(vector<int>& A, vector<int>& B) {
        unordered_set<int> a(A.begin(), A.end());      // 集合 A
        long long sumA = accumulate(A.begin(), A.end(), 0LL);
        long long sumB = accumulate(B.begin(), B.end(), 0LL);
        long long diff = (sumA - sumB) / 2;            // 双方糖果差值的一半
        for (int c : B)
            if (a.count((int)(c + diff))) return {(int)(c + diff), c};  // c+diff 在 A 中
        return {};
    }
};
