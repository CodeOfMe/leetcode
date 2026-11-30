// 1007. Minimum Domino Rotations For Equal Row
#include "common.h"

// 候选值只可能是 A[0] 或 B[0]。对候选 c：若每一列都满足 A[i]==c 或 B[i]==c，
// 则最小转动次数为 n - max(A 中 c 的个数, B 中 c 的个数)。取两候选最小值，无解返回 -1。
int minDominoRotations(int* A, int ASize, int* B, int BSize) {
    int n = ASize;
    int best = ASize + 1;  // 等价于 Python 的 inf 上界
    int cand[2] = {A[0], B[0]};
    for (int k = 0; k < 2; k++) {
        int c = cand[k];
        int countA = 0, countB = 0;
        bool ok = true;
        for (int i = 0; i < n; i++) {
            if (A[i] != c && B[i] != c) { ok = false; break; }
            if (A[i] == c) countA++;
            if (B[i] == c) countB++;
        }
        if (ok) {
            int m = countA > countB ? countA : countB;
            int cost = n - m;
            if (cost < best) best = cost;
        }
    }
    return best <= n ? best : -1;
}
