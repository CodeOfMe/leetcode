// 962. Maximum Width Ramp
import java.util.*;
class Solution {
    public int maxWidthRamp(int[] A) {
        int n = A.length;
        Integer[] idx = new Integer[n];
        for (int i = 0; i < n; i++) idx[i] = i;
        // 稳定排序，值相等时按下标升序（贴近 Python）
        Arrays.sort(idx, (a, b) -> Integer.compare(A[a], A[b]));
        // 忠实还原 Python：排序后逐元素处理，维护最小下标 ind 与答案 mx
        int ind = Integer.MAX_VALUE, mx = 0;
        int i = 0;
        while (i < n) {
            int j = i;
            int lo = idx[i], hi = idx[i];
            while (j + 1 < n && A[idx[j + 1]] == A[idx[i]]) {
                j++;
                lo = Math.min(lo, idx[j]);
                hi = Math.max(hi, idx[j]);
            }
            int count = j - i + 1;
            for (int t = 0; t < count; t++) {
                if (ind != Integer.MAX_VALUE) mx = Math.max(mx, hi - ind);
                ind = Math.min(ind, lo);
            }
            i = j + 1;
        }
        return mx;
    }
}
