// 977. Squares of a Sorted Array
import java.util.*;
class Solution {
    public int[] sortedSquares(int[] A) {
        // 每个元素平方后排序
        int[] res = new int[A.length];
        for (int i = 0; i < A.length; i++) res[i] = A[i] * A[i];
        Arrays.sort(res);
        return res;
    }
}
