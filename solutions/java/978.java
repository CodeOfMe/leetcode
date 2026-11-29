// 978. Longest Turbulent Subarray
import java.util.*;

class Solution {
    // 先用相邻比较得到趋势数组 arr（true 升序），再统计趋势交替的最长子数组
    public int maxTurbulenceSize(int[] A) {
        int n = A.length;
        if (n == 0) return 0;
        boolean[] arr = new boolean[n - 1];
        for (int i = 1; i < n; i++) arr[i - 1] = A[i - 1] < A[i];

        // 长度不足 2 时结果是 n，否则初始为 2（与 Python 的 1 + (len>1) 对齐）
        int cur = 1 + (n > 1 ? 1 : 0), mx = cur;
        for (int i = 1; i < n - 1; i++) {
            // 相邻元素不等且趋势发生翻转，湍流长度 +1
            if (A[i] != A[i + 1] && arr[i] != arr[i - 1]) {
                cur += 1;
                mx = Math.max(cur, mx);
            } else {
                cur = 2;
            }
        }
        return mx;
    }
}
