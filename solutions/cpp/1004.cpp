// 1004. Max Consecutive Ones III
#include "common.h"

class Solution {
public:
    int longestOnes(vector<int>& A, int K) {
        // 初始化零的位置列表，包括边界值 -1 和 len(A)
        vector<int> zeros;
        zeros.push_back(-1);
        for (int i = 0; i < (int)A.size(); i++)
            if (A[i] == 0) zeros.push_back(i);
        zeros.push_back((int)A.size());

        int res = 0;
        // 遍历零的位置列表，找到最大连续 1 的长度
        for (int j = K + 1; j < (int)zeros.size(); j++)
            res = max(res, zeros[j] - zeros[j - K - 1] - 1);

        // 对应 Python 的 `res or K and len(A)`
        if (res == 0 && K != 0) res = (int)A.size();
        return res;
    }
};
