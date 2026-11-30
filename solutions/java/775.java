// 775. Global and Local Inversions
import java.util.*;
class Solution {
    public boolean isIdealPermutation(int[] A) {
        for (int i = 0; i < A.length; i++) {
            if (!(i - 1 <= A[i] && A[i] <= i + 1)) return false;
        }
        return true;
    }
}
