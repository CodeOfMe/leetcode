// 908. Smallest Range I
#include "common.h"
class Solution {
public:
    int smallestRangeI(vector<int>& A, int K) {
        int mn = A[0], mx = A[0];
        for (int x : A) { mn = min(mn, x); mx = max(mx, x); }
        int l = mn + K, r = mx - K;
        return l >= r ? 0 : r - l;
    }
};
