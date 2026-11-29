// 1131. Maximum Absolute Sum of Any Expression
import java.util.*;
class Solution {
    public int maxAbsValExpr(int[] arr1, int[] arr2) {
        int n = arr1.length;
        int[] l1 = new int[n], l2 = new int[n], l3 = new int[n], l4 = new int[n]; // 四种线性组合
        for (int i = 0; i < n; i++) {
            l1[i] = arr1[i] + arr2[i] + i;
            l2[i] = arr1[i] - arr2[i] + i;
            l3[i] = -arr1[i] + arr2[i] + i;
            l4[i] = -arr1[i] - arr2[i] + i;
        }
        int[] res = new int[4]; // 每个组合的 max - min
        res[0] = max(l1) - min(l1);
        res[1] = max(l2) - min(l2);
        res[2] = max(l3) - min(l3);
        res[3] = max(l4) - min(l4);
        return max(res);
    }
    private int max(int[] a) { int m = a[0]; for (int v : a) m = Math.max(m, v); return m; }
    private int min(int[] a) { int m = a[0]; for (int v : a) m = Math.min(m, v); return m; }
}
