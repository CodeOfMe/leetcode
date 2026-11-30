// 1007. Minimum Domino Rotations For Equal Row
import java.util.*;
class Solution {
    // 候选值只可能是 A[0] 或 B[0]。对候选 c：若每列满足 A[i]==c 或 B[i]==c，
    // 最小转动次数为 n - max(A 中 c 的个数, B 中 c 的个数)。取两候选最小，无解 -1。
    public int minDominoRotations(int[] A, int[] B) {
        int n = A.length;
        int best = n + 1;
        int[] cand = {A[0], B[0]};
        for (int c : cand) {
            int countA = 0, countB = 0;
            boolean ok = true;
            for (int i = 0; i < n; i++) {
                if (A[i] != c && B[i] != c) { ok = false; break; }
                if (A[i] == c) countA++;
                if (B[i] == c) countB++;
            }
            if (ok) best = Math.min(best, n - Math.max(countA, countB));
        }
        return best <= n ? best : -1;
    }
}
