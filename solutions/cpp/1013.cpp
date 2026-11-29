// 1013. Partition Array Into Three Parts With Equal Sum
#include "common.h"
class Solution {
public:
    bool canThreePartsEqualSum(vector<int>& A) {
        int total = accumulate(A.begin(), A.end(), 0);
        // 对齐 Python 的 floor 整除 //
        int tar = total / 3;
        if (total % 3 != 0 && total < 0) tar -= 1;
        int sm = 0, cnt = 0;
        for (int a : A) {
            sm += a;
            if (sm == tar) { sm = 0; cnt += 1; }
        }
        return cnt == 3;
    }
};
