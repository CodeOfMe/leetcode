// 961. N-Repeated Element in Size 2N Array
#include "common.h"
class Solution {
public:
    int repeatedNTimes(vector<int>& A) {
        // 题目保证仅一个元素重复，返回第一个重复出现的即可
        for (int i = 0; i < (int)A.size(); i++)
            for (int j = i + 1; j < (int)A.size(); j++)
                if (A[i] == A[j]) return A[i];
        return A[0];
    }
};
