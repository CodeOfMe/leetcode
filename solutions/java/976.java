// 976. Largest Perimeter Triangle
import java.util.*;
class Solution {
    public int largestPerimeter(int[] A) {
        // 排序后从大到小检查相邻三边能否构成三角形，返回第一个（最大）周长
        Arrays.sort(A);
        for (int i = A.length - 1; i >= 2; i--) {
            if (A[i] < A[i - 1] + A[i - 2]) return A[i] + A[i - 1] + A[i - 2];
        }
        return 0;
    }
}
