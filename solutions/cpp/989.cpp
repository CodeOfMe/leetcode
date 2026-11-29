// 989. Add to Array-Form of Integer
#include "common.h"
class Solution {
public:
    vector<int> addToArrayForm(vector<int>& A, int K) {
        // 从末位开始把 K 逐位加进去
        for (int i = (int)A.size() - 1; i >= 0; i--) {
            int t = A[i] + K;
            A[i] = t % 10;
            K = t / 10;
        }
        // 剩余 K 的数字位数
        vector<int> res;
        while (K > 0) { res.push_back(K % 10); K /= 10; }
        reverse(res.begin(), res.end());
        res.insert(res.end(), A.begin(), A.end());
        return res;
    }
};
