// 978. Longest Turbulent Subarray
import java.util.*;
class Solution {
    public int maxTurbulenceSize(int[] A) {
        int n = A.length;
        if (n == 0) return 0;
        // 记录每对相邻元素是否成升序
        boolean[] arr = new boolean[n - 1];
        for (int i = 1; i < n; i++) arr[i - 1] = A[i - 1] < A[i];
        int cur = 1 + (n > 1 ? 1 : 0);
        int mx = cur;
        for (int i = 1; i < arr.length; i++) {
            if (A[i] != A[i + 1] && arr[i] != arr[i - 1]) { cur++; mx = Math.max(mx, cur); }
            else cur = 2;
        }
        return mx;
    }
}
