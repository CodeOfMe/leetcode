// 1014. Best Sightseeing Pair
#include "common.h"
class Solution {
public:
    int maxScoreSightseeingPair(vector<int>& A) {
        int pre = 0, mx = INT_MIN; // mx 对应 -inf
        for (int j = 0; j < (int)A.size(); j++) {
            int a = A[j];
            mx = max(mx, pre + a - j);
            pre = max(pre, a + j);
        }
        return mx;
    }
};
