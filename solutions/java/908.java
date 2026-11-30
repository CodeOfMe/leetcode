// 908. Smallest Range I
import java.util.*;
class Solution {
    public int smallestRangeI(int[] A, int K) {
        int mn = A[0], mx = A[0];
        for (int x : A) { mn = Math.min(mn, x); mx = Math.max(mx, x); }
        int l = mn + K, r = mx - K;
        return l >= r ? 0 : r - l;
    }
}
