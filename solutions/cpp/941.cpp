// 941. Valid Mountain Array
#include "common.h"
class Solution {
public:
    bool validMountainArray(vector<int>& A) {
        int n = A.size();
        if (n == 0) return false;
        int mx = A[0], i = 0;
        for (int k = 1; k < n; k++) if (A[k] > mx) { mx = A[k]; i = k; }
        if (!(0 < i && i < n - 1)) return false;
        for (int k = 0; k < i; k++) if (!(A[k] < A[k + 1])) return false;
        for (int k = i; k < n - 1; k++) if (!(A[k] > A[k + 1])) return false;
        return true;
    }
};
