// 896. Monotonic Array
#include "common.h"
class Solution {
public:
    bool isMonotonic(vector<int>& A) {
        bool nonDecreasing = true, nonIncreasing = true;
        for (int i = 1; i < (int)A.size(); i++) {
            if (A[i] < A[i - 1]) nonDecreasing = false;   // 破坏非递减
            if (A[i] > A[i - 1]) nonIncreasing = false;   // 破坏非递增
        }
        return nonDecreasing || nonIncreasing;
    }
};
