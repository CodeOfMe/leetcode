// 1014. Best Sightseeing Pair
#include "common.h"

int maxScoreSightseeingPair(int* A, int ASize) {
    int pre = 0;
    int mx = INT_MIN; // 对应 -inf
    for (int j = 0; j < ASize; j++) {
        int a = A[j];
        int cand = pre + a - j;
        if (cand > mx) mx = cand;
        int v = a + j;
        if (v > pre) pre = v;
    }
    return mx;
}
