// 896. Monotonic Array
import java.util.*;
class Solution {
    public boolean isMonotonic(int[] A) {
        boolean nonDecreasing = true, nonIncreasing = true;
        for (int i = 1; i < A.length; i++) {
            if (A[i] < A[i - 1]) nonDecreasing = false;    // 破坏非递减
            if (A[i] > A[i - 1]) nonIncreasing = false;    // 破坏非递增
        }
        return nonDecreasing || nonIncreasing;
    }
}
